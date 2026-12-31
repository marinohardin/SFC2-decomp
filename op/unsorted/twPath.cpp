#include <windows.h>
#include "Tiger/tsay.h"
#include "Tiger/tFSSession.h"
#include "Tiger/tCountMap.h"
#include "Tiger/tFSCookiePart.h"

// MATCH-ONLY: makes VC6 emit mRemove (STARFLEETOP 0x00621680, 0x00621820, 0x00621940), claimed on
// its definition in Tiger/tCountMap.h, in this unit; its caller is tFSSession::~tFSSession in
// Tiger/tgfsys.cpp.
template class tCookieManager<tVolume,twVolume>;
template class tCookieManager<tDir,twDir>;
template class tCookieManager<tPath,twPath>;

// MATCH-ONLY: as fn_emit_tCookie below, for tgVolume's default constructor (STARFLEETOP
// 0x00622500, claimed in Tiger/tFSSession.h). Not a class of the original.
class fn_emit_tgVolume: public tgVolume
{
public:
	fn_emit_tgVolume();
};

// MATCH-ONLY: the original's instance of tCookie's default constructor (0x00621e50) is the
// compiler's copy of the inline function in Tiger/tgfsys.h; with inline expansion off, a definition
// makes this unit emit it. Not a function of the original.
#pragma inline_depth( 0 )
fn_emit_tgVolume::fn_emit_tgVolume()
{
}

void fn_emit_twPath( twPath *path )
{
	path->~twPath();
}

void fn_emit_tCookie()
{
	tCookie cookie;

	BindPart( tFSCookiePart );
}
#pragma inline_depth()

// The destructor is the compiler's own.
// FUNCTION: STARFLEETOP 0x00621670 ??1tgPath@@QAE@XZ

// FUNCTION: STARFLEETOP 0x00621b60
template <>
tCountMap<tSession,tFSSession,std::less<tSession> >::iterator tCountMap<tSession,tFSSession,std::less<tSession> >::find( tSession &key )
{
	iterator	it( fHead );

	for ( ; it.fNode != 0; it.fNode = it.fNode->fNext )
		if ( it.fn_00621680_deref().fKey.fCookie == key.fCookie )
			break;
	return it;
}

// FUNCTION: STARFLEETOP 0x00621cb0
// FUNCTION: STARFLEETOP 0x00621cd0
tCountMap<tSession,tFSSession,std::less<tSession> >::tMapPair::~tMapPair()
{
}

// HYPOTHESIS: the original's is probably the compiler's own for the pair, which destroys the
// iterator parent's list; it is specialised here, the one unit that holds it.
// FUNCTION: STARFLEETOP 0x00621e70
// FUNCTION: STARFLEETOP 0x00621e90
tCountMap<tVolIterator,tVolIterParent,std::less<tVolIterator> >::tMapPair::~tMapPair()
{
}

// FUNCTION: STARFLEETOP 0x00621ec0
template <>
tCountMap<tPathIterator,tPathIterParent,std::less<tPathIterator> >::iterator tCountMap<tPathIterator,tPathIterParent,std::less<tPathIterator> >::find( tPathIterator &key )
{
	iterator	it( fHead );

	for ( ; it.fNode != 0; it.fNode = it.fNode->fNext )
		if ( it.fn_00621680_deref().fKey.fCookie == key.fCookie )
			break;
	return it;
}

// FUNCTION: STARFLEETOP 0x00622070
// FUNCTION: STARFLEETOP 0x00622090
tCountMap<tDirIterator,tDirIterParent,std::less<tDirIterator> >::tMapPair::~tMapPair()
{
}

// FUNCTION: STARFLEETOP 0x006220c0
template <>
tCountMap<tVolume,twVolume,std::less<tVolume> >::tMapPair &tCountMap<tVolume,twVolume,std::less<tVolume> >::iterator::operator*()
{
	if ( fNode == 0 )
		throw "Access to uninitialized iterator";
	return *fNode;
}

// FUNCTION: STARFLEETOP 0x006220e0
template <>
tCountMap<tPath,twPath,std::less<tPath> >::iterator tCountMap<tPath,twPath,std::less<tPath> >::end( void )
{
	return iterator( 0 );
}

// FUNCTION: STARFLEETOP 0x00622260
// FUNCTION: STARFLEETOP 0x00622280
tCountMap<tPathIterator,tPathIterParent,std::less<tPathIterator> >::tMapPair::~tMapPair()
{
}

// FUNCTION: STARFLEETOP 0x00622540
// FUNCTION: STARFLEETOP 0x00622560
tCountMap<tVolume,twVolume,std::less<tVolume> >::tMapPair::~tMapPair()
{
}

// FUNCTION: STARFLEETOP 0x006227e0
// FUNCTION: STARFLEETOP 0x00622800
tCountMap<tDir,twDir,std::less<tDir> >::tMapPair::~tMapPair()
{
}

// FUNCTION: STARFLEETOP 0x00622b90
// FUNCTION: STARFLEETOP 0x00622bb0
tCountMap<tPath,twPath,std::less<tPath> >::tMapPair::~tMapPair()
{
}

// The session at +0x3c is left invalid, and the copy starts with no open file.
// FUNCTION: STARFLEETOP 0x00622c40
twPath::twPath( const twPath &other )
{
	f_04 = other.f_04;
	f_14 = other.f_14;
	f_44 = other.f_44;
	f_7c = other.f_7c;
	f_54 = other.f_54;
	f_a8 = other.f_a8;
	f_a4 = INVALID_HANDLE_VALUE;
}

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
