// MATCH-ONLY: declares 0x0043571b's member in the widely included header.
#define TGSOUNDPART_FN_0043571B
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

// HYPOTHESIS: sets the byte slot 118 returns; its vtable slot is not known.
// FUNCTION: STARFLEETOP 0x0043571b
void tgSoundPart::fn_0043571b()
{
    field_0x128 = 1;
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

// HYPOTHESIS: asks the channel list at 0x40 through its slot 26.
// FUNCTION: STARFLEETOP 0x00435784
unsigned char tgSoundPart::fn_00435784(long handle)
{
    return field_0x40.vfunction26(handle);
}

// HYPOTHESIS: slot 124 (the global volume factor) is this one by its type and address order.
// FUNCTION: STARFLEETOP 0x00435794
double tgSoundPart::vfunction124()
{
    return field_0x60;
}

// FUNCTION: STARFLEETOP 0x00435798
double tgSoundPart::vfunction125()
{
    return field_0x58;
}

// HYPOTHESIS: slot 76 returns the global pan.
// FUNCTION: STARFLEETOP 0x0043579c
long tgSoundPart::vfunction76()
{
    return field_0x50;
}

// HYPOTHESIS: slot 77 returns the global volume.
// FUNCTION: STARFLEETOP 0x004357a0
long tgSoundPart::vfunction77()
{
    return field_0x54;
}

// FUNCTION: STARFLEETOP 0x004357a4
double tgSoundPart::fn_004357a4()
{
    return field_0xb8;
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

// HYPOTHESIS: sets the time callback slot 128 returns.
// FUNCTION: STARFLEETOP 0x004357d6
void tgSoundPart::fn_004357d6(double (*function)())
{
    field_0xb0 = function;
}

// HYPOTHESIS: slot 90 queues a delay command (slot 89) for slot 125's value plus delay.
// FUNCTION: STARFLEETOP 0x004357e3
unsigned char tgSoundPart::vfunction90(long channel, double delay, unsigned char immediate)
{
    return mAddDelayCommand(channel, vfunction125() + delay, immediate);
}

// HYPOTHESIS: slot 25 returns the truth at 0x12a.
// FUNCTION: STARFLEETOP 0x0043580d
unsigned char tgSoundPart::vfunction25()
{
    return field_0x12a;
}

// FUNCTION: STARFLEETOP 0x00435814
void tgSoundPart::mLoadingNowIsOK(unsigned char value)
{
    field_0x12a = value;
}

// FUNCTION: STARFLEETOP 0x00435821
// MATCH-ONLY: spells out the compiler-generated deleting destructor, which no
// destructor definition here leads to.
void* tgSoundPart::scalar_deleting_destructor(unsigned char flags)
{
    this->tgSoundPart::~tgSoundPart();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
