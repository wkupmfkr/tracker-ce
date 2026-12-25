// PNEM CE: Song Loop.

#include "songLoop.h"

#include "config.h"

#define SL_LOCK() DISABLE_GLOBAL_INTERRUPTS()
#define SL_UNLOCK() ENABLE_GLOBAL_INTERRUPTS()

namespace songloop
{

namespace
{

struct State
{
    uint8_t active;  // a block loops, or waits for the song to get there
    uint8_t entered; // the song has played inside the block since the loop started
    uint8_t first;
    uint8_t last;
    uint8_t pending;     // a preload decision for the pattern at pendingFrom
    uint8_t pendingFrom; // the position it was made at
    uint8_t pendingPos;  // the position the pattern end goes to
};

volatile State state;

// The Song screen's list block (main loop only).
uint8_t listBlockFirst;
uint8_t listBlockLength;

} // namespace

int16_t nextPattern(const Song& song)
{
    const uint8_t pos = *song.playlistPos;
    if (state.pending && state.pendingFrom == pos)
    {
        return song.playlist[state.pendingPos];
    }
    if (!state.active)
    {
        return -1;
    }

    uint8_t next;
    if (pos >= state.first && pos <= state.last)
    {
        state.entered = 1;
        next = pos < state.last ? pos + 1 : state.first;
    }
    else if (!state.entered && pos < state.first)
    {
        return -1; // the block is ahead: the song plays on
    }
    else
    {
        next = state.first; // the block is behind, or was moved away from the play position
    }
    if (song.playlist[next] == 0)
    {
        return -1;
    }
    state.pendingFrom = pos;
    state.pendingPos = next;
    state.pending = 1;
    return song.playlist[next];
}

int8_t switchNext(const Song& song)
{
    const bool ours = state.pending && state.pendingFrom == *song.playlistPos;
    state.pending = 0;
    if (!ours)
    {
        return -1;
    }
    *song.playlistPos = state.pendingPos;
    return 1;
}

bool keepPerformance()
{
    return state.active;
}

uint8_t leftLabel(bool stopped, bool songMode, bool blockSelected)
{
    if (state.active && !stopped)
    {
        return 2;
    }
    return blockSelected && (stopped || songMode) ? 1 : 0;
}

bool press(bool stopped, bool songMode, uint8_t first, uint8_t last)
{
    if (state.active)
    {
        // Continue Song: the block plays out (once more if its next pattern is already
        // loading), then the song goes on
        SL_LOCK();
        state.active = 0;
        state.entered = 0;
        SL_UNLOCK();
        return true;
    }
    if (!stopped && !songMode)
    {
        return false; // a pattern loop: CE's Continue Song first
    }
    SL_LOCK();
    state.first = first;
    state.last = last;
    state.entered = 0;
    state.active = 1;
    SL_UNLOCK();
    return true;
}

void setBlock(uint8_t first, uint8_t last)
{
    SL_LOCK();
    state.first = first;
    state.last = last;
    SL_UNLOCK();
}

void setListBlock(uint8_t first, uint8_t length)
{
    listBlockFirst = first;
    listBlockLength = length;
}

uint8_t listFirst()
{
    return listBlockFirst;
}

uint8_t listLength()
{
    return listBlockLength;
}

bool listFrame(uint8_t* first, uint8_t* last)
{
    const bool shown = state.active ? listBlockLength >= 1 : listBlockLength >= 2;
    if (!shown)
    {
        return false;
    }
    *first = listBlockFirst;
    *last = listBlockFirst + listBlockLength - 1;
    return true;
}

bool active()
{
    return state.active;
}

bool looping(uint8_t pos)
{
    return state.active && pos >= state.first && pos <= state.last;
}

bool armed(uint8_t pos)
{
    return state.active && (pos < state.first || pos > state.last);
}

void songPositionSet()
{
    state.pending = 0;
}

void stopped()
{
    state.active = 0;
    state.entered = 0;
    state.pending = 0;
}

} // namespace songloop
