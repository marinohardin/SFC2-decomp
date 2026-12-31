#include <windows.h>

#define TVOLUME_OUT_OF_LINE_COPY	// MATCH-ONLY: 0x00636250 calls the copy (0x00633e40)
#define TDIR_OUT_OF_LINE_COPY	// MATCH-ONLY: 0x006364e0 calls the copy (0x00633e80)
#define TCOOKIEMANAGER_OUT_OF_LINE_RESOLVE	// MATCH-ONLY: 0x00636ad0 is defined here
#include "Tiger/tFSCookiePart.h"
#include "unsorted/fn_006353f0_tree.h"

// MATCH-ONLY: with inline expansion off, makes this unit emit the original's instance of tCookie's
// assignment, claimed below as the compiler writes it. Not a function of the original.
#pragma inline_depth( 0 )
void fn_emit_tCookie_assign( tCookie &cookie, const tCookie &other )
{
	cookie = other;
}
#pragma inline_depth()

// MATCH-ONLY: the original's instance of tPathIterator's copy constructor (0x00636040) is the
// compiler's copy of the inline function in Tiger/tgfsys.h; with inline expansion off, a copy makes
// this unit emit it. Not a function of the original.
#pragma inline_depth( 0 )
void fn_emit_tPathIterator_copy( tPathIterator &iterator )
{ tPathIterator copy( iterator ); }
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x00636080 ??4tCookie@@QAEAAV0@ABV0@@Z

typedef std::map<twQueueName, twIORequestQueue *> fn_006360a0_map;

// MATCH-ONLY: declared as specializations, so that VC6 calls them and emits no copy of them.
template<> void fn_00684120_tree::iterator::_Dec();	// 0x006847e0
template<> fn_00684120_tree::iterator fn_00684120_tree::_Insert( _Nodeptr _X, _Nodeptr _Y, const value_type& _V );	// 0x00637160

// The library's insert of the map of request queues, with the tree's expanded.
// FUNCTION: STARFLEETOP 0x006360a0
template<> fn_006360a0_map::_Pairib fn_006360a0_map::insert( const value_type& _X )
{
	_Imp::_Pairib _Ans = _Tr.insert( _X );
	return ( _Pairib( _Ans.first, _Ans.second ) );
}

// MATCH-ONLY: makes this unit emit the insert above. Not a function of the original.
#pragma inline_depth( 0 )
void fn_emit_006360a0( fn_006360a0_map &map, const fn_006360a0_map::value_type &value ) { map.insert( value ); }
#pragma inline_depth()

// MATCH-ONLY: tgVolume::mCookie (STARFLEETOP 0x00634e50, unsorted/tgVolume.cpp) as the volume's
// mMake has it expanded inline.
inline tVolume fn_00636250_mCookie( tgVolume &volume, tVolume &cookie )
{
	volume.f_34 = cookie;
	return volume.f_34;
}

// MATCH-ONLY: a new cookie, with the constructor of tVolume from a cookie written as
// tVolIterator's is: the original has it expanded inline here, where the one in Tiger/tgfsys.h calls
// tCookie's (STARFLEETOP 0x00635770).
inline void fn_00636250_new( tVolume &volume, int32u cookie )
{
	volume.fCookie = cookie;
	volume.fSession.fCookie = tSession::kInvalidCookie;
}

// HYPOTHESIS: the volume's instance, with the volume iterator's code (STARFLEETOP 0x006358e0).
// MATCH-ONLY: unsorted/fn_00635360.cpp has an inline form of it for 0x006354c0, which expands it.
// FUNCTION: STARFLEETOP 0x00636250
template<> tVolume tCookieManager<tVolume,twVolume>::mMake( twVolume &item )
{
	tVolume	ret;

	if ( fValues.fn_00621250_count( item ) != 0 )
	{
		ret = fValues.fn_00621250_addUse( item );
		item.fn_006358e0_session().mAddCookie( ret );
	}
	else
	{
		fn_00636250_new( ret, f_00++ );
		item.fn_006358e0_session().mAddCookie( ret );
		fn_00636250_mCookie( item, ret );
		fValues.fMaps[ret.fCookie & 0xff][ret] = item;
		// MATCH-ONLY: three inline calls with no effect on the code, for their share of the inline
		// budget, as in the volume iterator's instance: without them VC6 expands the cookie's
		// assignment, which the original calls.
		ret != ret;
		ret != ret;
		ret != ret;
	}
	return ret;
}

// MATCH-ONLY: a new cookie, as fn_00636250_new.
inline void fn_006364e0_new( tDir &dir, int32u cookie )
{
	dir.fCookie = cookie;
	dir.fSession.fCookie = tSession::kInvalidCookie;
}

// HYPOTHESIS: the directory's instance, with the volume's code (STARFLEETOP 0x00636250).
// FUNCTION: STARFLEETOP 0x006364e0
template<> tDir tCookieManager<tDir,twDir>::mMake( twDir &item )
{
	tDir	ret;

	if ( fValues.fn_00621250_count( item ) != 0 )
	{
		ret = fValues.fn_00621250_addUse( item );
		item.fn_006358e0_session().mAddCookie( ret );
	}
	else
	{
		fn_006364e0_new( ret, f_00++ );
		item.fn_006358e0_session().mAddCookie( ret );
		item.mCookie( ret );
		fValues.fMaps[ret.fCookie & 0xff][ret] = item;
		// MATCH-ONLY: three inline calls with no effect on the code, for their share of the inline
		// budget, as in the volume's instance.
		ret != ret;
		ret != ret;
		ret != ret;
	}
	return ret;
}

// FUNCTION: STARFLEETOP 0x00636770
iTruth twDir::operator==( const twDir &other )
{
	return f_64 == other.f_64 && f_4c.fCookie == other.f_4c.fCookie;
}

// HYPOTHESIS: the path's instance, with the volume's code (STARFLEETOP 0x00636250).
// FUNCTION: STARFLEETOP 0x006367b0
template<> tPath tCookieManager<tPath,twPath>::mMake( twPath &item )
{
	tPath	ret;

	if ( fValues.fn_00621250_count( item ) != 0 )
	{
		ret = fValues.fn_00621250_addUse( item );
		item.fn_006358e0_session().mAddCookie( ret );
	}
	else
	{
		ret = tPath( f_00++ );
		item.fn_006358e0_session().mAddCookie( ret );
		item.mCookie( ret );
		fValues.fMaps[ret.fCookie & 0xff][ret] = item;
	}
	return ret;
	// MATCH-ONLY: four inline calls that are never reached, for their share of the inline budget, as
	// in the volume's instance. After the return, they also leave too little of it for the cookie's
	// copy (0x00407c5b) in the returned path's, which the original calls.
	ret != ret;
	ret != ret;
	ret != ret;
	ret != ret;
}

// FUNCTION: STARFLEETOP 0x00636a90
iTruth twPath::operator==( const twPath &other )
{
	return f_54 == other.f_54 && f_3c.fCookie == other.f_3c.fCookie;
}

// HYPOTHESIS: the code of the session's instance, which 0x00620320 has expanded inline.
// FUNCTION: STARFLEETOP 0x00636ad0
template<> twPath *tCookieManager<tPath,twPath>::mResolve( tPath &cookie )
{
	int32u	index = cookie.fCookie & 0xff;
	tMap::iterator it( 0 );
	it = fValues.fMaps[index].fn_00621680_mFind( cookie );

	if ( it.fNode == 0 || it.fNode->fCount == 0 )
		throw "Use of invalid cookie to resolve an item";
	return &fValues.fMaps[cookie.fCookie & 0xff][cookie];
}

// The library's equal_range of the map of request queues.
// FUNCTION: STARFLEETOP 0x00636e70
template<> fn_00684120_tree::_Paircc fn_00684120_tree::equal_range( const twQueueName& _Kv ) const
{
	return ( _Paircc( const_iterator( _Lbound( _Kv ) ), const_iterator( _Ubound( _Kv ) ) ) );
}

// The _Erase of the tree 0x006353f0 destroys. The original's tree keeps its nil node at +8, which
// the toolchain's library does not, so it is read from there.
// FUNCTION: STARFLEETOP 0x00636ef0
template<> void fn_00684120_tree::_Erase( _Nodeptr root )
{
	for ( _Nodeptr next = root; next != *(_Nodeptr *)( (char *)this + 8 ); root = next )
	{
		_Erase( _Right( next ) );
		next = _Left( next );
		_Destval( &_Value( root ) );
		operator delete( root );
	}
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
struct fn_00636ef0_use : public fn_00684120_tree { void use( _Nodeptr root ) { _Erase( root ); } };
void fn_emit_00636ef0( fn_00636ef0_use* tree ) { tree->use( 0 ); }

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
	f_3c = other.f_3c;
	f_44 = other.f_44;
	return *this;
}

// FUNCTION: STARFLEETOP 0x00636f30
template<> int32u tValueCountMap<tVolume,twVolume,std::less<tVolume> >::count( tVolume &key )
{
	tMap::tMapPair	*pair;

	for ( pair = fMaps[key.fCookie & 0xff].fHead; pair != 0; pair = pair->fNext )
		if ( pair->fKey.fCookie == key.fCookie )
			break;
	if ( pair == 0 )
		return 0;
	return pair->fCount;
}

// FUNCTION: STARFLEETOP 0x00636f70
template<> int32u tValueCountMap<tDir,twDir,std::less<tDir> >::count( tDir &key )
{
	tMap::tMapPair	*pair;

	for ( pair = fMaps[key.fCookie & 0xff].fHead; pair != 0; pair = pair->fNext )
		if ( pair->fKey.fCookie == key.fCookie )
			break;
	if ( pair == 0 )
		return 0;
	return pair->fCount;
}

// FUNCTION: STARFLEETOP 0x00636fb0
template<> twPath &tValueCountMap<tPath,twPath,std::less<tPath> >::operator[]( tPath &key )
{
	tMap	&map = fMaps[key.fCookie & 0xff];
	return map[key];
}

// FUNCTION: STARFLEETOP 0x00636fd0
template<> int32u tValueCountMap<tPath,twPath,std::less<tPath> >::count( tPath &key )
{
	tMap::tMapPair	*pair;

	for ( pair = fMaps[key.fCookie & 0xff].fHead; pair != 0; pair = pair->fNext )
		if ( pair->fKey.fCookie == key.fCookie )
			break;
	if ( pair == 0 )
		return 0;
	return pair->fCount;
}
