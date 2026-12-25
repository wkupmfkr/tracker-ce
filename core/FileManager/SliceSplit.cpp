#include <cmath>
#include "SliceSplit.h"
#include "fileManager.h"
#include "VoiceStreamManager.h"
#include "mtAudioEngine.h"
#include <algorithm>
#include <cstdio>
#include <cstring>

SliceSplit sliceSplit;

const char* SliceSplit::begin(int src) {
    if (busy() || newFileManager.getCurrentOperation() != fmNoOperation)
        return "Please wait for file operations";
    if (sequencer.getSeqState() != Sequencer::SEQ_STATE_STOP || sequencer.isRec())
        return "Stop playback and recording first";
    if (src < 0 || src >= kSampleInstrumentsCount) return "Select a sample instrument";
    const auto& original = mtProject.instrument[src];
    if (!original.isActive || original.playMode != playModeBeatSlice || !original.sample.length)
        return "Select a Beat Slice instrument";
    tableSize = 0;
    count = original.sliceNumber;
    if (count < 1 || count > MAX_SLICE_NUMBER) return "No valid slices";
    int found = 0;
    for (int i = 0; i < kSampleInstrumentsCount && found < count; ++i)
        if (i != src && !mtProject.instrument[i].isActive) slots[found++] = i;
    if (found != count) return "Not enough empty instrument slots";
    // Marker coordinates are normalized; do not include audio before the first marker.
    for (int i = 0; i < count; ++i)
        boundary[i] = uint64_t(original.slices[i]) * original.sample.length / MAX_16BIT;
    boundary[count] = original.sample.length;
    for (int i = 0; i < count; ++i)
        if (boundary[i] >= boundary[i + 1]) return "Empty or unordered slice boundaries";
    channels = newFileManager.isInstrumentStereo(src) ? 2 : 1;
    uint64_t bytes = uint64_t(boundary[count] - boundary[0]) * channels * sizeof(int16_t);
    source = src;
    return reserve(bytes);
}

// One contiguous output instrument, assembled out of place in unused sample RAM.
// Nothing is inserted until all source windows have been read.
const char* SliceSplit::beginTable(const uint8_t* order, unsigned size)
{
    if (busy() || newFileManager.getCurrentOperation() != fmNoOperation ||
        newFileManager.getStatus() != fmIdle) return "Wait for file operations";
    if (sequencer.getSeqState() != Sequencer::SEQ_STATE_STOP || sequencer.isRec())
        return "Stop playback and recording";
    if (!order || size < 2 || size >= kSampleInstrumentsCount)
        return "Select at least two slots";
    int dst = -1;
    for (int i = 0; i < kSampleInstrumentsCount; ++i)
        if (!mtProject.instrument[i].isActive && !mtProject.instrument[i].sample.length)
        { dst = i; break; }
    if (dst < 0) return "No empty sample slot";
    channels = 1;
    for (unsigned k = 0; k < size; ++k)
    {
        const unsigned idx = order[k];
        if (idx >= kSampleInstrumentsCount) return "Invalid slot";
        for (unsigned j = 0; j < k; ++j)
            if (order[j] == idx) return "Duplicate slot";
        const auto& inst = mtProject.instrument[idx];
        const auto& mem = mtProject.sampleMemory[idx];
        if (!inst.isActive || inst.sample.length < 2) return "Empty or invalid sample";
        if (mem.isStreamed || !mem.address[0]) return "Load sources into RAM";
        if (inst.sample.length > kStreamPreCacheFrames ||
            (mem.ramFrames && mem.ramFrames < inst.sample.length))
            return "Trim to one cycle first";
        if (newFileManager.isInstrumentStereo(idx)) channels = 2;
        tableOrder[k] = idx;
    }
    tableSize = size;
    slots[0] = dst;
    count = 1;
    source = order[0];
    boundary[0] = 0;
    boundary[1] = 512 * size;
    return reserve(uint64_t(boundary[1]) * channels * sizeof(int16_t));
}

// Same periodic eight-lobe interpolation as WT Cycle Single. One batch never
// crosses a window. A mono source is duplicated when building a stereo table.
void SliceSplit::stageTable(uint32_t n, int16_t* dest)
{
    const int idx = tableOrder[frame / 512];
    const int len = mtProject.instrument[idx].sample.length;
    const int ch = newFileManager.isInstrumentStereo(idx) ? channel : 0;
    const auto* data = mtProject.sampleMemory[idx].address[ch];
    const float stride = float(len) / 512.f;
    const float scale = std::max(1.f, stride);
    constexpr float pi = 3.14159265359f;
    for (uint32_t j = 0; j < n; ++j)
    {
        const float pos = ((frame & 511u) + j) * stride;
        if (len <= 512 && int(pos) == pos) { dest[j] = data[int(pos)]; continue; }
        const int low = int(ceilf(pos - 8.f * scale));
        const int high = int(floorf(pos + 8.f * scale));
        int k = low % len;
        if (k < 0) k += len;
        float sum = 0, weights = 0;
        for (int i = low; i <= high; ++i)
        {
            const float x = (i - pos) * (pi / scale);
            const float w = fabsf(x) < 0.00001f ? 1.f : sinf(x) * sinf(x * .125f) * (8.f / (x*x));
            sum += w * data[k];
            weights += w;
            if (++k == len) k = 0;
        }
        const float y = sum / weights;
        dest[j] = int16_t(std::max(-32768.f, std::min(32767.f, y + (y < 0 ? -.5f : .5f))));
    }
}

const char* SliceSplit::reserve(uint64_t bytes)
{
    uint32_t limit = std::min<uint32_t>(mtProject.max_memory, SAMPLE_MEMORY_SIZE);
    if (mtProject.used_memory > limit || bytes > limit - mtProject.used_memory)
        return "Not enough free sample RAM";
    // Refuse unexpected layouts rather than moving any existing sample blindly.
    uint64_t used = 0;
    for (int i = 0; i < kSampleInstrumentsCount; ++i) {
        const auto& inst = mtProject.instrument[i];
        const auto& mem = mtProject.sampleMemory[i];
        if (!inst.isActive) continue;
        uint32_t frames = mem.isStreamed ? mem.ramFrames :
                         (mem.ramFrames ? mem.ramFrames : inst.sample.length);
        int nch = newFileManager.isInstrumentStereo(i) ? 2 : 1;
        if (used > limit || inst.sample.address != externalRamSampleMemory + used / 2 ||
            mem.address[0] != inst.sample.address ||
            (nch == 2 && mem.address[1] != inst.sample.address + frames))
            return "Sample RAM layout needs reload";
        used += uint64_t(frames) * nch * 2;
    }
    if (used != mtProject.used_memory) return "Sample RAM layout needs reload";
    part = channel = 0; frame = staged = 0; total = bytes / 2;
    result = nullptr;
    for (int i = 0; i < kSampleInstrumentsCount; ++i) {
        blocked[i] = isBlockedInstrument[i];
        noteBlocked[i] = isBlockedNoteOn[i];
    }
    engine.blockAllNoteOn();
    sequencer.stopManualNotes();
    engine.cutAllVolumeEnvelopes();
    // Staging has at least one main-loop turn before memory is moved.
    phase = 1;
    newFileManager.setCurrentOperation(fmSplitSlices);
    newFileManager.setStatus(fmSplittingSlices);
    return nullptr;
}

int SliceSplit::progress() const {
    return phase == 1 ? int(uint64_t(staged) * 70 / total) : 70 + part * 30 / count;
}

void SliceSplit::finish(const char* message) {
    result = message;
    for (int i = 0; i < kSampleInstrumentsCount; ++i) {
        isBlockedInstrument[i] = blocked[i];
        isBlockedNoteOn[i] = noteBlocked[i];
    }
    phase = 0;
    newFileManager.setStatus(fmIdle);
    newFileManager.setCurrentOperation(fmNoOperation);
}

void SliceSplit::startReverse(uint32_t first, uint32_t end) {
    reverseLeft = first; reverseRight = end;
}

void SliceSplit::update() {
    if (!phase) return;
    if (phase == 1) {
        uint32_t length = boundary[part + 1] - boundary[part];
        uint32_t n = std::min<uint32_t>(4096, length - frame);
        int16_t* dest = externalRamSampleMemory + mtProject.used_memory / 2 + staged;
        if (tableSize) {
            const int idx = tableOrder[frame / 512];
            const uint32_t inFrames = mtProject.instrument[idx].sample.length;
            const uint32_t batch = std::max<uint32_t>(4, 65536u / std::max<uint32_t>(512, inFrames));
            n = std::min<uint32_t>(batch, 512u - (frame & 511u));
            stageTable(n, dest);
        }
        else if (!voiceStreamManager.readInstrumentFramesBlocking(source, channel,
                boundary[part] + frame, n, dest)) {
            finish("Read failed; no instruments changed"); return;
        }
        frame += n; staged += n;
        if (frame == length) {
            frame = 0;
            if (++channel == channels) { channel = 0; ++part; }
        }
        if (part == count) {
            if (tableSize && (mtProject.instrument[slots[0]].isActive ||
                              mtProject.instrument[slots[0]].sample.length)) {
                finish("Destination is no longer empty"); return;
            }
            part = 0; phase = 2;
            for (int i = 0; i < kSampleInstrumentsCount; ++i) engine.setBlockedInstrument(i);
        }
        return;
    }
    uint32_t used = mtProject.used_memory / 2;
    if (phase == 2) {
        insertion = used;
        for (int i = slots[part]; i < kSampleInstrumentsCount; ++i)
            if (mtProject.instrument[i].isActive) {
                insertion = mtProject.instrument[i].sample.address - externalRamSampleMemory;
                break;
            }
        words = (boundary[part + 1] - boundary[part]) * channels;
        // Rotate [old samples][staged slice] without scratch allocation. Subsequent
        // staged slices remain beyond used+words and are never overwritten.
        startReverse(insertion, used); phase = 3;
    }
    if (phase >= 3 && phase <= 5) {
        unsigned budget = 8192;
        while (reverseRight > reverseLeft + 1 && budget--) {
            --reverseRight;
            std::swap(externalRamSampleMemory[reverseLeft++], externalRamSampleMemory[reverseRight]);
        }
        if (reverseRight > reverseLeft + 1) return;
        if (phase == 3) { startReverse(used, used + words); phase = 4; return; }
        if (phase == 4) { startReverse(insertion, used + words); phase = 5; return; }
        commit();
        if (++part == count) { finish(nullptr); return; }
        phase = 2;
    }
}

void SliceSplit::commit() {
    int dst = slots[part];
    for (int i = dst; i < kSampleInstrumentsCount; ++i) {
        if (!mtProject.instrument[i].isActive) continue;
        auto& mem = mtProject.sampleMemory[i];
        mtProject.instrument[i].sample.address += words;
        mem.address[0] += words;
        if (mem.address[1]) mem.address[1] += words;
        voiceStreamManager.invalidateInstrumentVoices(i);
    }
    auto& inst = mtProject.instrument[dst];
    if (tableSize) newFileManager.setDefaultActiveInstrument(&inst);
    else inst = mtProject.instrument[source];
    inst.sample.address = externalRamSampleMemory + insertion;
    inst.sample.length = boundary[part + 1] - boundary[part];
    inst.playMode = playModeSingleShot;
    inst.useC3SampleRoot();
    inst.startPoint = inst.loopPoint1 = 0;
    inst.endPoint = inst.loopPoint2 = MAX_16BIT;
    inst.sliceNumber = inst.selectedSlice = inst.slicePlayThru = 0;
    std::memset(inst.slices, 0, sizeof(inst.slices));
    std::snprintf(inst.sample.file_name, sizeof(inst.sample.file_name), "%.24s_S%02d",
                  mtProject.instrument[source].sample.file_name, part + 1);
    if (tableSize)
    {
        inst.playMode = playModeWavetable;
        inst.sample.type = mtSampleTypeWavetable;
        inst.sample.wavetable_window_size = 512;
        inst.sample.wavetableWindowNumber = tableSize;
        inst.wavetableCurrentWindow = 0;
        inst.setLinearWT(true);
        // CE's wavetable table has 440 Hz at raw 57. Trkr A3 is raw 45.
        inst.tune = 12;
        inst.setStreamPreferred(false);
        std::snprintf(inst.sample.file_name, sizeof(inst.sample.file_name), "WT%02d_%02dx512", dst+1, int(tableSize));
    }
    std::snprintf(inst.name, sizeof(inst.name), "%02d", dst + 1);
    voiceStreamManager.clearInstrumentMetadata(dst);
    auto& mem = mtProject.sampleMemory[dst];
    mem = strSampleMemory{};
    mem.isStereo = channels == 2;
    mem.ramFrames = mem.preCacheFrames = inst.sample.length;
    mem.address[0] = inst.sample.address;
    mem.address[1] = inst.sample.address + (channels == 2 ? inst.sample.length : 0);
    mtProject.used_memory += words * 2;
    newFileManager.setInstrumentStructChanged(dst);
    newFileManager.setInstrumentSampleChanged(dst);
    newFileManager.setProjectStructChanged();
}
