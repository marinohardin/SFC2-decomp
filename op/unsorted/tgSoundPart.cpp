#include "Tiger/tgSound.h"

// HYPOTHESIS: slot 117 returns the word at 0x124 (next to the interrupt flag); the slot is a guess from the address order.
// FUNCTION: STARFLEETOP 0x0043570d
long tgSoundPart::vfunction117()
{
    return field_0x124;
}

// FUNCTION: STARFLEETOP 0x00435714
unsigned char tgSoundPart::vfunction118()
{
    return field_0x128;
}
