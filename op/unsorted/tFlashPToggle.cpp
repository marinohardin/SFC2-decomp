#include "unsorted/tFlashPToggle.h"

// MATCH-ONLY: the original ~tFlashPToggle at 0x004c9273 stores only the tFlasher vftable (through this+0x188, null-checked) and tail-jumps to ~tPushToggle; this empty body stores all three vftables, so only the deleting form matches
// FUNCTION: STARFLEETOP 0x004c9257
tFlashPToggle::~tFlashPToggle()
{
}
