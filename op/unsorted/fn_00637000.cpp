// Unit:      unsorted/fn_00637000.cpp

#include "Common/BaseTypes.h"
#include "unsorted/tSafeArray.h"
#include "Tiger/taudiopriority.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tValueBase.h"

class tSession;
class tFSSession;
class tDir;
class twDir;

#include "Tiger/tFSSession.h"
#include "Tiger/tgfsys.h"
#define TVALUECOUNTMAP_ITERATOR_AT	// MATCH-ONLY: 0x00637010 calls it
#include "Tiger/tCountMap.h"
#include "Tiger/tstring.h"
#include <map>

// The first pair of the first map that holds one, or the end.
// FUNCTION: STARFLEETOP 0x00637010
template<> tValueCountMap<tVolume,twVolume,std::less<tVolume> >::iterator tValueCountMap<tVolume,twVolume,std::less<tVolume> >::begin( void )
{
	for ( int32u index = 0; index < 0x100; index++ )
		if ( fMaps[index].fHead != 0 )
		{
			iterator	first( fMaps, index, tMap::iterator( fMaps[index].fHead ) );
			return first;
		}
	{
		iterator	last( fMaps, 0x100, tMap::iterator( 0 ) );
		return last;
	}
}

// The library's _Buynode of a map keyed by tString, which the original holds out of line.
// FUNCTION: STARFLEETOP 0x006373b0
template<> std::map<tString, int, less_ss>::_Imp::_Nodeptr std::map<tString, int, less_ss>::_Imp::_Buynode( _Nodeptr _Parg, char _Carg )
{
	_Nodeptr _S = (_Nodeptr)allocator._Charalloc( 1 * sizeof ( _Node ) );
	_Parent( _S ) = _Parg;
	_Color( _S ) = _Carg;
	_Isnil( _S ) = false;
	return ( _S );
}

// FUNCTION: STARFLEETOP 0x00637570
template<> tCountMap<tDir,twDir,std::less<tDir> > &tValueCountMap<tDir,twDir,std::less<tDir> >::mResolve( tDir &key )
{
	return fMaps[key.fCookie & 0xff];
}

// HYPOTHESIS: the position's last word is the pair it stands on.
// FUNCTION: STARFLEETOP 0x00637590
template<> tCountMap<tVolume,twVolume,std::less<tVolume> >::tMapPair &tValueCountMap<tVolume,twVolume,std::less<tVolume> >::iterator::operator*()
{
	if ( f_00 != 0 && f_04 < 0x100 )
	{
		if ( f_08 != 0 )
			return *(tCountMap<tVolume,twVolume,std::less<tVolume> >::tMapPair *)f_08;
		throw "Access to uninitialized iterator";
	}
	throw "Dereference of uninitialized or invalid iterator";
}

// FUNCTION: STARFLEETOP 0x006376b0
template<> iTruth tValueCountMap<tVolume,twVolume,std::less<tVolume> >::iterator::operator==( const iterator &other )
{
	return f_00 == other.f_00 && f_04 == other.f_04 && f_08 == other.f_08;
}

// FUNCTION: STARFLEETOP 0x006376e0
template<> tCountMap<tPath,twPath,std::less<tPath> >::iterator tCountMap<tPath,twPath,std::less<tPath> >::find( tPath &key )
{
	iterator	it( fHead );

	// MATCH-ONLY: the step is written out, as the original expands operator++ here.
	for ( ; it.fNode != 0; it.fNode = it.fNode->fNext )
		if ( it.fn_00621680_deref().fKey.fCookie == key.fCookie )
			break;
	return it;
}

// MATCH-ONLY: with inline expansion off, makes this unit emit the _Buynode above. Not a function of
// the original.
struct fn_006373b0_use : public std::map<tString, int, less_ss>::_Imp { void use(); };
#pragma inline_depth( 0 )
void fn_006373b0_use::use() { _Buynode( 0, 0 ); }
#pragma inline_depth()
