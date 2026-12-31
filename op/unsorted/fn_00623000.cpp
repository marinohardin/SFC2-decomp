// Unit:      unsorted/fn_00623000.cpp

#include <windows.h>
#include "Tiger/tsay.h"
#include "Tiger/tFSSession.h"
#include "Tiger/tCountMap.h"

// FUNCTION: STARFLEETOP 0x00623080
template <>
tCountMap<tPath,twPath,std::less<tPath> >::iterator tCountMap<tPath,twPath,std::less<tPath> >::iterator::operator++( int )
{
	iterator	old( *this );

	if ( fNode == 0 )
		throw "Access to uninitialized iterator";
	fNode = fNode->fNext;
	return old;
}
