#include "Tiger/tsay.h"
#include "Tiger/tFSSession.h"
#include "Tiger/tCountMap.h"

// MATCH-ONLY: makes VC6 emit mRemove (STARFLEETOP 0x00621680, 0x00621820, 0x00621940), claimed on
// its definition in Tiger/tCountMap.h, in this unit; its caller is tFSSession::~tFSSession in
// Tiger/tgfsys.cpp.
template class tCookieManager<tVolume,twVolume>;
template class tCookieManager<tDir,twDir>;
template class tCookieManager<tPath,twPath>;

// FUNCTION: STARFLEETOP 0x00622500
tgVolume::tgVolume(): f_34( 0 )
{
}

// MATCH-ONLY: the original's instance of tCookie's default constructor (0x00621e50) is the
// compiler's copy of the inline function in Tiger/tgfsys.h; with inline expansion off, a definition
// makes this unit emit it. Not a function of the original.
#pragma inline_depth( 0 )
void fn_emit_tCookie()
{
	tCookie cookie;
}
#pragma inline_depth()

// The session at +0x4c is left invalid: the original does not copy it.
// MATCH-ONLY: the cookies are copied word by word; assigned whole, as the original probably has
// them, VC6 stops expanding the cookies' default constructors inline.
// FUNCTION: STARFLEETOP 0x00622870
twDir::twDir( const twDir &other )
{
	f_04.fCookie = other.f_04.fCookie;
	f_04.fSession.fCookie = other.f_04.fSession.fCookie;
	f_14.fCookie = other.f_14.fCookie;
	f_14.fSession.fCookie = other.f_14.fSession.fCookie;
	f_24 = other.f_24;
	f_54.fCookie = other.f_54.fCookie;
	f_54.fSession.fCookie = other.f_54.fSession.fCookie;
	f_8c = other.f_8c;
	f_64 = other.f_64;
}
