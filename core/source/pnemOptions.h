// PNEM options adapted for Trkr38. Encoded in strInterfaceState padding.
#ifndef PNEM_OPTIONS_H_
#define PNEM_OPTIONS_H_

#include <stdint.h>

namespace pnem
{

enum Option : uint8_t
{
    kEightTrackView, // Pattern opens with 8 tracks (Note + Instr); a Pattern tap toggles 8 / 4
    kTrackWrap,      // Left on track 1 goes to track 16, Right on track 16 to track 1
    kPlayingNotes,   // Note pads during sequencer playback only
    kOptionCount
};

bool option(Option which);

extern uint8_t optionMenuValue[kOptionCount];
void optionsFromConfig();
void optionChanged();

} // namespace pnem

#endif /* PNEM_OPTIONS_H_ */
