#include <windows.h>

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

// MATCH-ONLY: with inline expansion off, makes this unit emit the original's instance of
// tDirIterator's copy constructor (0x00635da0), claimed in Tiger/tgfsys.h. Not a function of the
// original.
#pragma inline_depth( 0 )
void fn_emit_tDirIterator_copy( tDirIterator &iterator )
{
	tDirIterator copy( iterator );
}
#pragma inline_depth()
