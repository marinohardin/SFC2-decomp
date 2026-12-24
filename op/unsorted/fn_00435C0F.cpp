// Unit:      unsorted/fn_00435C0F.cpp
// Functions: 0x00435c0f to 0x00435fe6, 24 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tFSCookiePart.h"

// FUNCTION: STARFLEETOP 0x00435c66
template <>
tFileSystemCookieManager<twVolume,twDir,twPath>::tFileSystemCookieManager()
{
	f_04 = 0;
}

// HYPOTHESIS: the count map deletes the pairs of its list from the head, through their virtual
// destructor.
// FUNCTION: STARFLEETOP 0x00435f1c
// FUNCTION: STARFLEETOP 0x00435ec4
template <>
tCountMap<tSession,tFSSession,std::less<tSession> >::~tCountMap()
{
	while (fHead != 0)
	{
		tMapPair *pair = fHead;
		fHead = pair->fNext;
		delete pair;
	}
}

// MATCH-ONLY: the original's destructor body is empty; it only destroys the 256 maps.
// FUNCTION: STARFLEETOP 0x00435ee4
// FUNCTION: STARFLEETOP 0x00435f00
template <>
tValueCountMap<tSession,tFSSession,std::less<tSession> >::~tValueCountMap()
{
}

// FUNCTION: STARFLEETOP 0x00435fad
// FUNCTION: STARFLEETOP 0x00435f55
template <>
tCountMap<tVolIterator,tVolIterParent,std::less<tVolIterator> >::~tCountMap()
{
	while (fHead != 0)
	{
		tMapPair *pair = fHead;
		fHead = pair->fNext;
		delete pair;
	}
}

// MATCH-ONLY: the original's destructor body is empty; it only destroys the 256 maps.
// FUNCTION: STARFLEETOP 0x00435f75
// FUNCTION: STARFLEETOP 0x00435f91
template <>
tValueCountMap<tVolIterator,tVolIterParent,std::less<tVolIterator> >::~tValueCountMap()
{
}
