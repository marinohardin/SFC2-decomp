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

// HYPOTHESIS: slot 119 takes the lock at 0xf0: when its word is already 1 it only bumps the counter at 0x24, otherwise it spins on mAcquire; then it loops on slot 117 while that returns 1.
// FUNCTION: STARFLEETOP 0x00435723
void tgSoundPart::vfunction119()
{
    if (field_0xf0.fLock == 1)
    {
        field_0x24++;
    }
    else
    {
        while (field_0xf0.mAcquire() == 0)
        {
        }
    }
    while (mAreWeInInterruptMode() == 1)
    {
    }
}

// HYPOTHESIS: slot 120 undoes slot 119: it drops the counter at 0x24 while it is positive, otherwise releases the lock at 0xf0.
// FUNCTION: STARFLEETOP 0x00435757
void tgSoundPart::vfunction120()
{
    if (field_0x24 > 0)
    {
        field_0x24--;
    }
    else
    {
        field_0xf0.mRelease();
    }
}

// HYPOTHESIS: slot 121 clears the byte at 0x128 (the one slot 118 returns).
// FUNCTION: STARFLEETOP 0x0043576e
void tgSoundPart::vfunction121()
{
    field_0x128 = 0;
}

// HYPOTHESIS: slot 122 bumps the reentry count at 0xc8.
// FUNCTION: STARFLEETOP 0x00435776
void tgSoundPart::vfunction122()
{
    field_0xc8++;
}

// HYPOTHESIS: slot 123 undoes slot 122: it drops the reentry count at 0xc8.
// FUNCTION: STARFLEETOP 0x0043577d
void tgSoundPart::vfunction123(long field)
{
    field_0xc8--;
}

// FUNCTION: STARFLEETOP 0x00435798
double tgSoundPart::vfunction125()
{
    return field_0x58;
}

// FUNCTION: STARFLEETOP 0x0043579c
// HYPOTHESIS: the original's slot 77 is tgSoundPart's own; declaring it there moves a stack slot in
// tgSoundPart::mSetNumberOfSoundChannelCommands, so it is defined on the base and reads the derived member.
long tSoundPart::vfunction77()
{
    return ((tgSoundPart*)this)->field_0x50;
}

// FUNCTION: STARFLEETOP 0x004357a0
// HYPOTHESIS: slot 78 returns the word at 0x54; defined on the base like slot 77.
t3DListenerProfile* tSoundPart::mGet3DListener()
{
    return (t3DListenerProfile*)((tgSoundPart*)this)->field_0x54;
}

// FUNCTION: STARFLEETOP 0x004357ab
// HYPOTHESIS: slot 127 samples the time callback at 0xb0 into 0xb8, or 0 without one.
void tgSoundPart::vfunction127()
{
    if (field_0xb0 != 0)
        field_0xb8 = field_0xb0();
    else
        field_0xb8 = 0.0;
}

// FUNCTION: STARFLEETOP 0x004357cf
// HYPOTHESIS: slot 128 returns the time callback at 0xb0.
long tgSoundPart::vfunction128()
{
    return (long)field_0xb0;
}

// FUNCTION: STARFLEETOP 0x0043580d
// HYPOTHESIS: slot 25 returns the byte at 0x12a; defined on the base like slot 77, as declaring
// the override in tgSoundPart moves a stack slot in tgSoundPart::mSetNumberOfSoundChannelCommands.
unsigned char tSoundPart::vfunction25()
{
    return ((tgSoundPart*)this)->field_0x12a;
}
