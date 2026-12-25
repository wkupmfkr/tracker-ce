#include "fileManagerDefs.h"
#include "mtStructs.h"

#include "fileManager.h"
#include "fileTransfer.h"
#include "util_string.h"
#include <cr_section_macros.h>
#include <vector>
#include <cstring>
#include <cmath>

__NOINIT(EXTERNAL_RAM) static char s_drawWaveformPath[PATCH_SIZE];

// waveform draw import
uint32_t samplesCount = 0;
static uint32_t waveformRate = 44100, waveformDataOffset = 0;
static uint16_t waveformFrom = 0, waveformTo = MAX_16BIT;
uint32_t cFileManager::getImportingSampleRate() { return waveformRate; }
uint32_t waveformfileSizeLeft = 0;
int waveformChannels = 0;
float waveformStepSamples;
uint16_t waveBytesPerSample;
uint16_t waveformIndex;
std::vector<int8_t*>* waveformStepLower;
std::vector<int8_t*>* waveformStepUpper;

uint16_t waveformAudioFormat;
uint16_t waveformBitsPerSample;

static inline int16_t getConvertedSample(uint32_t& sample);

void cFileManager::updateDrawSampleWaveform()
{
    switch (currentOperationStep)
    {
        case 0: drawSampleWaveformInit(); break;
        case 1: drawSampleWaveformUpdate(); break;
        case 2: drawSampleWaveformFinish(); break;
        default: stopOperationWithError(fmDrawingSampleWaveformError); break;
    }
}

uint32_t cFileManager::getImportingSamplesCount()
{
    return samplesCount;
}

void cFileManager::drawSampleWaveformInit()
{
    if (fileSystem->isFileOpen(wavfile))
    {
        fileSystem->closeFile(wavfile, false);
    }

    [[maybe_unused]] auto [isOpen, fileHandle] =
      fileSystem->openFile(s_drawWaveformPath, FileSystem::FileOpenMode::kRead, &wavfile);

    if (!isOpen)
    {
        stopOperationWithError(fmDrawingSampleWaveformError);
        return;
    }

    strWavFileHeader wavHeader;
    if (!readHeader(&wavHeader, wavfile) || !checkSampleValid(wavHeader))
    {
        fileSystem->closeFile(wavfile, false);
        stopOperationWithError(fmDrawingSampleWaveformError);
        return;
    }

    size_t fileAvailable = fileSystem->getFileAvailable(wavfile);

    waveformRate = wavHeader.sampleRate;
    waveformChannels = wavHeader.numChannels;
    waveformDataOffset = fileSystem->getFileSize(wavfile) - fileAvailable;
    waveBytesPerSample = (wavHeader.bitsPerSample / 8) * wavHeader.numChannels;
    if (!waveBytesPerSample || !waveformRate || wavHeader.numChannels > 2 ||
        !(wavHeader.bitsPerSample == 8 || wavHeader.bitsPerSample == 16 || wavHeader.bitsPerSample == 24 || wavHeader.bitsPerSample == 32)) {
        fileSystem->closeFile(wavfile, false);
        stopOperationWithError(fmDrawingSampleWaveformError); return;
    }
    for (auto p : *waveformStepLower) memset(p, 0, 600);
    for (auto p : *waveformStepUpper) memset(p, 0, 600);
    waveformBitsPerSample = wavHeader.bitsPerSample;
    waveformAudioFormat = wavHeader.AudioFormat;
    waveformfileSizeLeft =
      (fileAvailable <= wavHeader.subchunk2Size) ? fileAvailable : wavHeader.subchunk2Size;

    samplesCount = waveformfileSizeLeft / waveBytesPerSample;

    waveformStepLower->erase(waveformStepLower->begin() +
                               std::min<int>(wavHeader.numChannels, waveformStepLower->size()),
                             waveformStepLower->end());
    waveformStepUpper->erase(waveformStepUpper->begin() +
                               std::min<int>(wavHeader.numChannels, waveformStepUpper->size()),
                             waveformStepUpper->end());

    if (samplesCount == 0 || waveformfileSizeLeft == 0) {
        fileSystem->closeFile(wavfile, false);
        stopOperationWithError(fmDrawingSampleWaveformError); return;
    }

    waveformStepSamples = samplesCount / 600.0f;
    if (waveformStepSamples < 1)
    {
        waveformStepSamples = 1;
    }

    waveformIndex = 0;

    moveToNextOperationStep();
}

void cFileManager::drawSampleWaveformUpdate()
{
    if (!fileSystem->isFileOpen(wavfile)) { stopOperationWithError(fmDrawingSampleWaveformError); return; }
    // Bound SD work per UI tick; each zoom reads the requested source range anew.
    const uint32_t first = uint64_t(samplesCount) * waveformFrom / MAX_16BIT;
    const uint32_t end = uint64_t(samplesCount) * waveformTo / MAX_16BIT;
    const uint32_t span = std::max<uint32_t>(1, end - first);
    const int sampleBytes = waveformBitsPerSample / 8;
    for (int batch = 0; batch < 32 && waveformIndex < 600; ++batch, ++waveformIndex) {
        const uint32_t frame = std::min(samplesCount - 1, first + uint32_t(uint64_t(span) * waveformIndex / 600));
        for (int ch = 0; ch < int(waveformStepLower->size()); ++ch) {
            uint32_t input = 0;
            if (!fileSystem->seekFile(waveformDataOffset + frame * waveBytesPerSample + ch * sampleBytes, wavfile) ||
                fileSystem->readFile(&input, sampleBytes, wavfile) != size_t(sampleBytes)) {
                fileSystem->closeFile(wavfile, false); stopOperationWithError(fmDrawingSampleWaveformError); return;
            }
            int amplitude = std::abs(int(getConvertedSample(input))) / 300;
            (*waveformStepUpper)[ch][waveformIndex] = amplitude;
            (*waveformStepLower)[ch][waveformIndex] = -amplitude;
        }
    }
    if (waveformIndex == 600) { fileSystem->closeFile(wavfile, false); moveToNextOperationStep(); }
}

static inline int16_t getConvertedSample(uint32_t& sample)
{
    uint8_t* inputData = (uint8_t*)&sample;

    switch (waveformAudioFormat)
    {
        case wavFormatPCM:
            switch (waveformBitsPerSample)
            {
                case 8: return (((int16_t)*inputData) - 128) << 8;
                case 16: return *(int16_t*)(inputData);
                case 24:
                {
                    // to avoid unaligned access
                    uint8_t lowerByte = inputData[1];
                    uint8_t upperByte = inputData[2];

                    return (int16_t)((uint16_t)lowerByte | (uint16_t)upperByte << 8);
                }
                case 32: return *(int16_t*)(&inputData[2]);
                default: return 0; // unsupported format
            }
        case wavFormatFloat: return (int16_t)(*((float*)inputData) * INT16_MAX);
        default: return 0; // unsupported format
    }
}

void cFileManager::drawSampleWaveformFinish()
{
    if (fileSystem->isFileOpen(wavfile))
    {
        fileSystem->closeFile(wavfile, false);
    }

    status = fmDrawingSampleWaveformEnd;
    currentOperationStep = 0;
    currentOperation = fmNoOperation;
}

bool cFileManager::drawSampleWaveform(const char* filePath,
                                      std::vector<int8_t*>& lower,
                                      std::vector<int8_t*>& upper, uint16_t from, uint16_t to)
{
    stopAutosave();

    if (status != fmIdle)
        return false;
    if (currentOperation != fmNoOperation)
        return false;
    if (filePath == nullptr || filePath[0] == '\0')
        return false;

    polystrncpy(s_drawWaveformPath, filePath, sizeof(s_drawWaveformPath));
    if (to <= from) return false;
    waveformFrom = from; waveformTo = to;
    waveformStepLower = &lower;
    waveformStepUpper = &upper;

    status = fmDrawingSampleWaveform;
    currentOperationStep = 0;
    currentOperation = fmDrawSampleWaveform;

    return true;
}
