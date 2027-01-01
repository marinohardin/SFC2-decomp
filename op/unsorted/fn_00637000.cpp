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
#include <windows.h>
#include "unsorted/twIORequest.h"
#include <map>

typedef std::map<twQueueName, twIORequestQueue *>::_Imp fn_00684120_tree;

// MATCH-ONLY: declared as a specialization, so that VC6 calls it and emits no copy of it.
namespace std
{
template<> void _Construct( fn_00684120_tree::value_type* _P, const fn_00684120_tree::value_type& _V );	// 0x00637750
}

// Past the last map, on no pair.
// FUNCTION: STARFLEETOP 0x00621a60
template<> tValueCountMap<tVolume,twVolume,std::less<tVolume> >::iterator tValueCountMap<tVolume,twVolume,std::less<tVolume> >::end( void )
{
	iterator	last( fMaps, 0x100, tMap::iterator( 0 ) );
	return last;
}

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

// MATCH-ONLY: tCountMap's iterator step, which the original expands in the two functions below;
// Tiger/tCountMap.h declares it only, as other units call it.
template <class tPosition>
inline tPosition fn_006370a0_step( tPosition &position )
{
	tPosition	old( position );

	if ( position.fNode == 0 )
		throw "Access to uninitialized iterator";
	position.fNode = position.fNode->fNext;
	return old;
}

// The step to the next pair: through the rest of its map, then to the first pair of a later one.
// FUNCTION: STARFLEETOP 0x006370a0
template<> tValueCountMap<tDirIterator,tDirIterParent,std::less<tDirIterator> >::iterator tValueCountMap<tDirIterator,tDirIterParent,std::less<tDirIterator> >::iterator::operator++( int )
{
	if ( f_00 != 0 && f_04 < 0x100 )
	{
		iterator	old( *this );
		tCountMap<tDirIterator,tDirIterParent,std::less<tDirIterator> >::iterator	*position = &f_08;

		fn_006370a0_step( *position );
		if ( position->fNode != 0 )
			return old;
		while ( ++f_04 < 0x100 )
			if ( f_00[f_04].fHead != 0 )
			{
				position->fNode = f_00[f_04].fHead;
				return old;
			}
		position->fNode = 0;
		return old;
	}
	throw "Access to uninitialized or invalid iterator";
}

// The library's _Insert of the map of request queues, with _Buynode and the rotations expanded.
// FUNCTION: STARFLEETOP 0x00637160
template<> fn_00684120_tree::iterator fn_00684120_tree::_Insert( _Nodeptr _X, _Nodeptr _Y, const value_type& _V )
{
	_Nodeptr _Z = _Buynode( _Y, _Red );
	_Left( _Z ) = _Nil, _Right( _Z ) = _Nil;
	std::_Construct( &_Value( _Z ), _V );
	++_Size;
	if ( _Y == _Head || _X != _Nil || key_compare( _Kfn()( _V ), _Key( _Y ) ) )
	{
		_Left( _Y ) = _Z;
		if ( _Y == _Head )
		{
			_Root() = _Z;
			_Rmost() = _Z;
		}
		else if ( _Y == _Lmost() )
			_Lmost() = _Z;
	}
	else
	{
		_Right( _Y ) = _Z;
		if ( _Y == _Rmost() )
			_Rmost() = _Z;
	}
	for ( _X = _Z; _X != _Root() && _Color( _Parent( _X ) ) == _Red; )
		if ( _Parent( _X ) == _Left( _Parent( _Parent( _X ) ) ) )
		{
			_Y = _Right( _Parent( _Parent( _X ) ) );
			if ( _Color( _Y ) == _Red )
			{
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Y ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				_X = _Parent( _Parent( _X ) );
			}
			else
			{
				if ( _X == _Right( _Parent( _X ) ) )
				{
					_X = _Parent( _X );
					_Lrotate( _X );
				}
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				_Rrotate( _Parent( _Parent( _X ) ) );
			}
		}
		else
		{
			_Y = _Left( _Parent( _Parent( _X ) ) );
			if ( _Color( _Y ) == _Red )
			{
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Y ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				_X = _Parent( _Parent( _X ) );
			}
			else
			{
				if ( _X == _Left( _Parent( _X ) ) )
				{
					_X = _Parent( _X );
					_Rrotate( _X );
				}
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				_Lrotate( _Parent( _Parent( _X ) ) );
			}
		}
	_Color( _Root() ) = _Black;
	return ( iterator( _Z ) );
}

// MATCH-ONLY: with inline expansion off, makes this unit emit the _Insert above. Not a function of
// the original.
struct fn_00637160_use : public fn_00684120_tree { void use( const value_type& value ); };
#pragma inline_depth( 0 )
void fn_00637160_use::use( const value_type& value ) { _Insert( 0, 0, value ); }
#pragma inline_depth()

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

// The volumes' step to the next pair, as the directory iterators' above.
// FUNCTION: STARFLEETOP 0x006373d0
template<> tValueCountMap<tVolume,twVolume,std::less<tVolume> >::iterator tValueCountMap<tVolume,twVolume,std::less<tVolume> >::iterator::operator++( int )
{
	if ( f_00 != 0 && f_04 < 0x100 )
	{
		iterator	old( *this );
		tCountMap<tVolume,twVolume,std::less<tVolume> >::iterator	*position = &f_08;

		fn_006370a0_step( *position );
		if ( position->fNode != 0 )
			return old;
		while ( ++f_04 < 0x100 )
			if ( f_00[f_04].fHead != 0 )
			{
				position->fNode = f_00[f_04].fHead;
				return old;
			}
		position->fNode = 0;
		return old;
	}
	throw "Access to uninitialized or invalid iterator";
}

// The directories' step to the next pair, as the directory iterators' above.
// FUNCTION: STARFLEETOP 0x006374a0
template<> tValueCountMap<tDir,twDir,std::less<tDir> >::iterator tValueCountMap<tDir,twDir,std::less<tDir> >::iterator::operator++( int )
{
	if ( f_00 != 0 && f_04 < 0x100 )
	{
		iterator	old( *this );
		tCountMap<tDir,twDir,std::less<tDir> >::iterator	*position = &f_08;

		fn_006370a0_step( *position );
		if ( position->fNode != 0 )
			return old;
		while ( ++f_04 < 0x100 )
			if ( f_00[f_04].fHead != 0 )
			{
				position->fNode = f_00[f_04].fHead;
				return old;
			}
		position->fNode = 0;
		return old;
	}
	throw "Access to uninitialized or invalid iterator";
}

// FUNCTION: STARFLEETOP 0x00637570
template<> tCountMap<tDir,twDir,std::less<tDir> > &tValueCountMap<tDir,twDir,std::less<tDir> >::mResolve( tDir &key )
{
	return fMaps[key.fCookie & 0xff];
}

// FUNCTION: STARFLEETOP 0x00637590
template<> tCountMap<tVolume,twVolume,std::less<tVolume> >::tMapPair &tValueCountMap<tVolume,twVolume,std::less<tVolume> >::iterator::operator*()
{
	if ( f_00 != 0 && f_04 < 0x100 )
	{
		if ( f_08.fNode != 0 )
			return *f_08.fNode;
		throw "Access to uninitialized iterator";
	}
	throw "Dereference of uninitialized or invalid iterator";
}

// The paths' step to the next pair, as the directory iterators' above.
// FUNCTION: STARFLEETOP 0x006375e0
template<> tValueCountMap<tPath,twPath,std::less<tPath> >::iterator tValueCountMap<tPath,twPath,std::less<tPath> >::iterator::operator++( int )
{
	if ( f_00 != 0 && f_04 < 0x100 )
	{
		iterator	old( *this );
		tCountMap<tPath,twPath,std::less<tPath> >::iterator	*position = &f_08;

		fn_006370a0_step( *position );
		if ( position->fNode != 0 )
			return old;
		while ( ++f_04 < 0x100 )
			if ( f_00[f_04].fHead != 0 )
			{
				position->fNode = f_00[f_04].fHead;
				return old;
			}
		position->fNode = 0;
		return old;
	}
	throw "Access to uninitialized or invalid iterator";
}

// FUNCTION: STARFLEETOP 0x006376b0
template<> iTruth tValueCountMap<tVolume,twVolume,std::less<tVolume> >::iterator::operator==( const iterator &other )
{
	return f_00 == other.f_00 && f_04 == other.f_04 && f_08.fNode == other.f_08.fNode;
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
