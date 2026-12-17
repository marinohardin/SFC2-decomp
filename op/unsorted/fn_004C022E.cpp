
#include "unsorted/tValueBase.h"

// HYPOTHESIS: the game speed at 0x009250a0, which tGameSpeedBar shows; its name is not known. Its atexit
// destructor (0x004c0244) tests a guard bit first, so the original is probably a static data member.
// FUNCTION: STARFLEETOP 0x004c0238
// FUNCTION: STARFLEETOP 0x004c022e
tMinMaxFloat g_009250a0;
