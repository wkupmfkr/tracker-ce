#pragma once
#include <stdint.h>

namespace trkrLive
{
// Single aligned snapshot per track, written by the sequencer. No heap or pre-SDRAM init.
extern volatile uint32_t voice[16];
// Last attack survives note-off so a 50 ms meter can still show a short gate.
extern volatile uint32_t attack[8];
// The project itself owns the faders. No runtime cache to carry into the
// next song. MIDI instrument records 8..15 are storage only, not routing.
// Reserved [0:1] are input mappings. The global bus uses record 0.
uint8_t level(int index);
bool setLevel(int index, int value);

inline int scaled(int track, int velocity)
{
    if (track < 8 || track >= 16 || velocity <= 0) return velocity;
    const int v = velocity * level(track - 8) / 127;
    return v > 0 ? v : 1; // MIDI velocity 0 means note-off.
}
inline void trigger(int track, int note, unsigned mask, int velocity, bool sample = false)
{
    if (unsigned(track) >= 16) return;
    if (velocity <= 0 || unsigned(note) > 127 || mask == 0)
    {
        voice[track] = 0;
        return;
    }
    voice[track] = unsigned(note) | ((mask & 0x7fffu) << 8) | (sample ? 0x80000000u : 0u);
    if (track >= 8)
    {
        auto& event = attack[track - 8];
        event = ((event + 256u) & ~255u) | unsigned(velocity);
    }
}
} // namespace trkrLive
