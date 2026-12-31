// Unit:      unsorted/fn_00622000.cpp

#include <windows.h>
#include "Tiger/tsay.h"
#include "Tiger/tFSSession.h"
#include "Tiger/tCountMap.h"

// FUNCTION: STARFLEETOP 0x00622d40
template <>
tCountMap<tSession,tFSSession,std::less<tSession> >::iterator tCountMap<tSession,tFSSession,std::less<tSession> >::iterator::operator++( int )
{
	iterator	old( *this );

	if ( fNode == 0 )
		throw "Access to uninitialized iterator";
	fNode = fNode->fNext;
	return old;
}

// FUNCTION: STARFLEETOP 0x00622d70
template <>
tCountMap<tDirIterator,tDirIterParent,std::less<tDirIterator> >::iterator tCountMap<tDirIterator,tDirIterParent,std::less<tDirIterator> >::iterator::operator++( int )
{
	iterator	old( *this );

	if ( fNode == 0 )
		throw "Access to uninitialized iterator";
	fNode = fNode->fNext;
	return old;
}

// FUNCTION: STARFLEETOP 0x00622da0
template <>
tCountMap<tVolume,twVolume,std::less<tVolume> >::iterator tCountMap<tVolume,twVolume,std::less<tVolume> >::iterator::operator++( int )
{
	iterator	old( *this );

	if ( fNode == 0 )
		throw "Access to uninitialized iterator";
	fNode = fNode->fNext;
	return old;
}

// FUNCTION: STARFLEETOP 0x00622ef0
template <>
tCountMap<tDir,twDir,std::less<tDir> >::iterator tCountMap<tDir,twDir,std::less<tDir> >::iterator::operator++( int )
{
	iterator	old( *this );

	if ( fNode == 0 )
		throw "Access to uninitialized iterator";
	fNode = fNode->fNext;
	return old;
}
