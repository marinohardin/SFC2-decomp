// Unit:      unsorted/fn_006635B0.cpp
// Functions: 0x006635b0 to 0x00663600, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define TSOUNDSELECTION_SET_DONE_PLAYING
#include "Tiger/tgSound.h"

// HYPOTHESIS: the callback is the long at +0x20, inside field_0x4.
// FUNCTION: STARFLEETOP 0x00663600
void tSoundSelection::mSetDonePlaying(void (*callback)(long))
{
    *(void (**)(long))&field_0x4[0x1c] = callback;
}
