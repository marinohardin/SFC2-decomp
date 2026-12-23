#include "unsorted/tListMember.h"

// FUNCTION: STARFLEETOP 0x00621470
tListMember &tListMember::operator=(tListMember &aMember)
{
    mPrevious = aMember.mPrevious;
    mNext = aMember.mNext;
    return *this;
}
