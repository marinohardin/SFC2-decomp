#include "Tiger/tFSCookiePart.h"

// FUNCTION: STARFLEETOP 0x00636770
iTruth twDir::operator==( const twDir &other )
{
	return f_64 == other.f_64 && f_4c.fCookie == other.f_4c.fCookie;
}

// FUNCTION: STARFLEETOP 0x00636a90
iTruth twPath::operator==( const twPath &other )
{
	return f_54 == other.f_54 && f_40 == other.f_40;
}

// MATCH-ONLY: stands in for a use of the list's assignment (STARFLEETOP 0x00636b60, defined in
// unsorted/tQueue.h) by a function of this unit that is not written yet.
template class tQueueList<tDir>;

// MATCH-ONLY: written out, though the original's is likely the compiler's, as nothing in this unit
// emits it yet.
// FUNCTION: STARFLEETOP 0x00636b80
tgVolume &tgVolume::operator=( const tgVolume &other )
{
	f_04 = other.f_04;
	f_2c = other.f_2c;
	f_34 = other.f_34;
	return *this;
}

// MATCH-ONLY: written out, though the original's is likely the compiler's, as nothing in this unit
// emits it yet.
// FUNCTION: STARFLEETOP 0x00636bb0
tgDir &tgDir::operator=( const tgDir &other )
{
	f_04 = other.f_04;
	f_14 = other.f_14;
	f_24 = other.f_24;
	f_4c = other.f_4c;
	f_54 = other.f_54;
	return *this;
}

// MATCH-ONLY: written out, though the original's is likely the compiler's, as nothing in this unit
// emits it yet.
// FUNCTION: STARFLEETOP 0x00636c00
tgPath &tgPath::operator=( const tgPath &other )
{
	f_04 = other.f_04;
	f_14 = other.f_14;
	f_40 = other.f_40;
	f_44 = other.f_44;
	return *this;
}
