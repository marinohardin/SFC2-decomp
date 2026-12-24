#include <windows.h>

#define TVOLITERATOR_OUT_OF_LINE_COPY	// MATCH-ONLY: 0x006358e0 calls the copy (0x006345b0)
#include "Tiger/tFSCookiePart.h"
#include "Tiger/tstring.h"
#include "unsorted/twIORequest.h"
#include "unsorted/fn_006dc5c0_tree.h"

#include "unsorted/fn_006353f0_tree.h"














































// The tree's destructor.
// FUNCTION: STARFLEETOP 0x006353f0
void fn_006353f0_tree::fn_006353f0()
{
	eraseRange( begin(), end() );
	operator delete( _Head );
	_Head = 0, _Size = 0;
	operator delete( _Nil );
	_Nil = 0;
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

// HYPOTHESIS: the volume iterator's instance, which also hands the cookie to the parent's session;
// tCookieManager<tSession,tFSSession>'s (STARFLEETOP 0x00621250, unsorted/fn_00621000.cpp) has no
// session to hand it to. Not exact: the original calls tQueueList's assignment out of line,
// where VC6 expands it here, and ebx and edi are swapped.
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
		fValues.fMaps[ret.fCookie & 0xff][ret] = item;
	}
	return ret;
}

// MATCH-ONLY: with inline expansion off, makes this unit emit the original's instance of
// tDirIterator's copy constructor (0x00635da0), claimed in Tiger/tgfsys.h. Not a function of the
// original.
#pragma inline_depth( 0 )
void fn_emit_tDirIterator_copy( tDirIterator &iterator )
{
	tDirIterator copy( iterator );
}
#pragma inline_depth()
