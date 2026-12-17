//	fn_004A0000.cpp: functions of page 0x004a0000 with no unit or class evidence.
// Evidence:  page (original file unknown)

#include "unsorted/tListMember.h"

// The body is shared through COMDAT folding with other classes' setters of the word at +8.
// FUNCTION: STARFLEETOP 0x004a037a
void tListMember::vfunction7(tListMember *aMember)
{
    mNext = aMember;
}
