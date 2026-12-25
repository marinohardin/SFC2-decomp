#include <windows.h>

#define TVOLITERATOR_OUT_OF_LINE_COPY	// MATCH-ONLY: 0x006358e0 calls the copy (0x006345b0)
#define TPATHITERATOR_OUT_OF_LINE_COPY	// MATCH-ONLY: 0x00635de0 calls the copy (0x00636040)
#include "Tiger/tFSCookiePart.h"
#include "Tiger/tstring.h"
#include "unsorted/twIORequest.h"
#include "unsorted/fn_006dc5c0_tree.h"

#include "unsorted/fn_006353f0_tree.h"














































// The tree's destructor.
// FUNCTION: STARFLEETOP 0x006353f0
void fn_006353f0_tree::fn_006353f0()
{
	destroy();
}





// FUNCTION: STARFLEETOP 0x00635770
tCookie::tCookie( int32u cookie )
{
	fCookie = cookie;
}

// FUNCTION: STARFLEETOP 0x00635790
iTruth twVolume::operator==( const twVolume &other ) const
{
	return f_44 == other.f_44 && f_2c.fCookie == other.f_2c.fCookie;
}

// FUNCTION: STARFLEETOP 0x006357d0
tPath tFileSystemCookieManager<twVolume,twDir,twPath>::mMake( twPath &path )
{
	f_04++;
	return fPathCookies.mMake( path );
}

// FUNCTION: STARFLEETOP 0x00635800 ??_G?$tQueue@VtwIORequest@@@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x00635850 ??_GtQueueObj@?$tQueue@VtwIORequest@@@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x00635890 ??_GtQueueObj@?$tQueue@VtwQueueName@@@@UAEPAXI@Z

// MATCH-ONLY: the parent's assignment, member by member as the compiler's own. The linker folded the
// volume list's assignment with the directory list's (STARFLEETOP 0x00636b60), the one symbol the
// table has for it; the casts name it.
inline void fn_006358e0_assign( tVolIterParent &to, const tVolIterParent &from )
{
	(tQueueList<tDir> &)to.fVolumes = (const tQueueList<tDir> &)from.fVolumes;
	to.f_10 = from.f_10;
	to.f_18 = from.f_18;
}

// HYPOTHESIS: the volume iterator's instance, which also hands the cookie to the parent's session;
// tCookieManager<tSession,tFSSession>'s (STARFLEETOP 0x00621250, unsorted/fn_00621000.cpp) has no
// session to hand it to.
// The directory and path iterators' (STARFLEETOP 0x00635b40 and 0x00635de0) have the same code.
// MATCH-ONLY: written as a specialization, so that the unit makes no instance for the paths, which
// 0x006357d0 calls.
// FUNCTION: STARFLEETOP 0x006358e0
template<> tVolIterator tCookieManager<tVolIterator,tVolIterParent>::mMake( tVolIterParent &item )
{
	tVolIterator	ret;

	if ( fValues.fn_00621250_count( item ) != 0 )
	{
		ret = fValues.fn_00621250_addUse( item );
		item.fn_006358e0_session().mAddCookie( ret );
	}
	else
	{
		ret = tVolIterator( f_00++ );
		item.fn_006358e0_session().mAddCookie( ret );
		item.mCookie( ret );
		fn_006358e0_assign( fValues.fMaps[ret.fCookie & 0xff][ret], item );
		// MATCH-ONLY: two inline calls with no effect on the code: without their share of the inline
		// budget VC6 expands the queue list's and the cookies' assignments, which the original calls.
		item == item;
		item == item;
	}
	return ret;
}

// MATCH-ONLY: the parent's assignment, as fn_006358e0_assign.
inline void fn_00635b40_assign( tDirIterParent &to, const tDirIterParent &from )
{
	to.fDirs = from.fDirs;
	to.f_10 = from.f_10;
	to.f_18 = from.f_18;
}

// MATCH-ONLY: the returned copy, reached through forwarding calls: the original calls the copy
// constructor (0x00635da0) out of line, which the compiler does past its eight levels of inline
// expansion, as tValueCountMap::fn_0061d8b0_index has it.
inline tDirIterator fn_00635b40_copy8( tDirIterator &it )	{ return it; }
inline tDirIterator fn_00635b40_copy7( tDirIterator &it )	{ return fn_00635b40_copy8( it ); }
inline tDirIterator fn_00635b40_copy6( tDirIterator &it )	{ return fn_00635b40_copy7( it ); }
inline tDirIterator fn_00635b40_copy5( tDirIterator &it )	{ return fn_00635b40_copy6( it ); }
inline tDirIterator fn_00635b40_copy4( tDirIterator &it )	{ return fn_00635b40_copy5( it ); }
inline tDirIterator fn_00635b40_copy3( tDirIterator &it )	{ return fn_00635b40_copy4( it ); }
inline tDirIterator fn_00635b40_copy2( tDirIterator &it )	{ return fn_00635b40_copy3( it ); }
inline tDirIterator fn_00635b40_copy( tDirIterator &it )	{ return fn_00635b40_copy2( it ); }

// HYPOTHESIS: the directory iterator's instance, with the volume iterator's code.
// FUNCTION: STARFLEETOP 0x00635b40
template<> tDirIterator tCookieManager<tDirIterator,tDirIterParent>::mMake( tDirIterParent &item )
{
	tDirIterator	ret;

	if ( fValues.fn_00621250_count( item ) != 0 )
	{
		ret = fValues.fn_00621250_addUse( item );
		item.fn_00635b40_session().mAddCookie( ret );
	}
	else
	{
		ret = tDirIterator( f_00++ );
		item.fn_00635b40_session().mAddCookie( ret );
		item.mCookie( ret );
		fn_00635b40_assign( fValues.fMaps[ret.fCookie & 0xff][ret], item );
		// MATCH-ONLY: an inline call with no effect on the code, for its share of the inline
		// budget, as in the volume iterator's instance.
		item == item;
	}
	return fn_00635b40_copy( ret );
}

// MATCH-ONLY: the parent's assignment, as fn_006358e0_assign; the path list's is folded too.
inline void fn_00635de0_assign( tPathIterParent &to, const tPathIterParent &from )
{
	(tQueueList<tDir> &)to.fPaths = (const tQueueList<tDir> &)from.fPaths;
	to.f_10 = from.f_10;
	to.f_18 = from.f_18;
}

// HYPOTHESIS: the path iterator's instance, with the volume iterator's code.
// FUNCTION: STARFLEETOP 0x00635de0
template<> tPathIterator tCookieManager<tPathIterator,tPathIterParent>::mMake( tPathIterParent &item )
{
	tPathIterator	ret;

	if ( fValues.fn_00621250_count( item ) != 0 )
	{
		ret = fValues.fn_00621250_addUse( item );
		item.fn_00635de0_session().mAddCookie( ret );
	}
	else
	{
		ret = tPathIterator( f_00++ );
		item.fn_00635de0_session().mAddCookie( ret );
		item.mCookie( ret );
		fn_00635de0_assign( fValues.fMaps[ret.fCookie & 0xff][ret], item );
		// MATCH-ONLY: two inline calls with no effect on the code, for their share of the inline
		// budget, as in the volume iterator's instance.
		item == item;
		item == item;
	}
	return ret;
}

// MATCH-ONLY: never called; constructing the queue makes VC6 emit 0x00635800.
void fn_00635800_use()
{
	new tQueue<twIORequest>;
}

// MATCH-ONLY: never called; constructing the nodes makes VC6 emit 0x00635850 and 0x00635890.
void fn_00635850_use( twIORequest &request, twQueueName &name )
{
	new tQueue<twIORequest>::tQueueObj( request );
	new tQueue<twQueueName>::tQueueObj( name );
}
