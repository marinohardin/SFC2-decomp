#include <windows.h>
#include "Tiger/tsay.h"
// MATCH-ONLY: the constructors of the values this unit's operator[] instances make; the header has
// the reasons.
#define TFSSESSION_COPY_THROWS_NOTHING
#define TVOLITERPARENT_INLINE
#define TWVOLUME_COPY_INLINE
#define TWDIR_CONSTRUCTOR_INLINE
#define TWPATH_CONSTRUCTOR
#define TQUEUELIST_CLEAR_IN_BODY
#include "Tiger/tFSSession.h"
#define TVALUECOUNTMAP_ITERATOR_COPY
#include "Tiger/tCountMap.h"
#include "Tiger/tFSCookiePart.h"

// MATCH-ONLY: makes VC6 emit mRemove (STARFLEETOP 0x00621680, 0x00621820, 0x00621940), claimed on
// its definition in Tiger/tCountMap.h, in this unit; its caller is tFSSession::~tFSSession in
// Tiger/tgfsys.cpp.
template class tCookieManager<tVolume,twVolume>;
template class tCookieManager<tDir,twDir>;
template class tCookieManager<tPath,twPath>;

// The destructor is the compiler's own.
// FUNCTION: STARFLEETOP 0x00621670 ??1tgPath@@QAE@XZ

// Steps to the next pair of the current map, or to the first pair of the next map that has one.
// MATCH-ONLY: the pair is stepped through a reference to it as the map's own iterator: the original
// reads the map and its index again after the step, as after a store through a pointer.
// FUNCTION: STARFLEETOP 0x00621aa0
template <>
tValueCountMap<tSession,tFSSession,std::less<tSession> >::iterator tValueCountMap<tSession,tFSSession,std::less<tSession> >::iterator::operator++( int )
{
	if ( f_00 == 0 || f_04 >= 256 )
		throw "Access to uninitialized or invalid iterator";

	iterator	old( *this );
	tCountMap<tSession,tFSSession,std::less<tSession> >::iterator	&pair = (tCountMap<tSession,tFSSession,std::less<tSession> >::iterator &)f_08;

	pair.fn_00621aa0_next();
	if ( f_08 != 0 )
		return old;
	for ( f_04++; f_04 < 256; f_04++ )
		if ( f_00[f_04].fHead != 0 )
		{
			pair.fNode = f_00[f_04].fHead;
			return old;
		}
	pair.fNode = 0;
	return old;
}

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

// HYPOTHESIS: inline, as operator[] has it expanded.
inline tCountMap<tSession,tFSSession,std::less<tSession> >::tMapPair::tMapPair( tSession &key, tFSSession &value ): fKey( key ), fValue( value )
{
	fNext = 0;
	fCount = 1;
}

// A found pair moves to the front of the map; a missing key gets a new pair with a default value.
// FUNCTION: STARFLEETOP 0x00621ba0
template <>
tFSSession &tCountMap<tSession,tFSSession,std::less<tSession> >::operator[]( tSession &key )
{
	tMapPair	*prev = 0;
	tMapPair	*pair;

	for ( pair = fHead; pair != 0; prev = pair, pair = pair->fNext )
		if ( pair->fKey.fCookie == key.fCookie )
			break;

	if ( pair == 0 )
	{
		tFSSession	value;

		pair = new tMapPair( key, value );
		if ( fHead != 0 )
			pair->fNext = fHead;
		else
			fTail = pair;
		fHead = pair;
	}
	else if ( prev != 0 )
	{
		prev->fNext = pair->fNext;
		pair->fNext = fHead;
		fHead = pair;
		if ( fTail == pair )
			fTail = prev;
	}
	return pair->fValue;
}

// FUNCTION: STARFLEETOP 0x00621cb0
// FUNCTION: STARFLEETOP 0x00621cd0
tCountMap<tSession,tFSSession,std::less<tSession> >::tMapPair::~tMapPair()
{
}

// HYPOTHESIS: inline, as operator[] has it expanded.
inline tCountMap<tVolIterator,tVolIterParent,std::less<tVolIterator> >::tMapPair::tMapPair( tVolIterator &key, tVolIterParent &value ): fKey( key ), fValue( value )
{
	fNext = 0;
	fCount = 1;
}

// As the session map's, with the keys compared through their virtual operator==.
// FUNCTION: STARFLEETOP 0x00621ce0
template <>
tVolIterParent &tCountMap<tVolIterator,tVolIterParent,std::less<tVolIterator> >::operator[]( tVolIterator &key )
{
	tMapPair	*prev = 0;
	tMapPair	*pair;

	for ( pair = fHead; pair != 0; prev = pair, pair = pair->fNext )
		if ( pair->fKey == key )
			break;

	if ( pair == 0 )
	{
		tVolIterParent	value;

		pair = new tMapPair( key, value );
		if ( fHead != 0 )
			pair->fNext = fHead;
		else
			fTail = pair;
		fHead = pair;
	}
	else if ( prev != 0 )
	{
		prev->fNext = pair->fNext;
		pair->fNext = fHead;
		fHead = pair;
		if ( fTail == pair )
			fTail = prev;
	}
	return pair->fValue;
}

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
// It stays below operator[] (0x00621ce0), which frees the new pair if this constructor throws: once
// VC6 has compiled the copy it knows that it throws nothing.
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

// HYPOTHESIS: inline, as operator[] has it expanded.
inline tCountMap<tDirIterator,tDirIterParent,std::less<tDirIterator> >::tMapPair::tMapPair( tDirIterator &key, tDirIterParent &value ): fKey( key ), fValue( value )
{
	fNext = 0;
	fCount = 1;
}

// As the volume iterator map's.
// FUNCTION: STARFLEETOP 0x00621f00
template <>
tDirIterParent &tCountMap<tDirIterator,tDirIterParent,std::less<tDirIterator> >::operator[]( tDirIterator &key )
{
	tMapPair	*prev = 0;
	tMapPair	*pair;

	for ( pair = fHead; pair != 0; prev = pair, pair = pair->fNext )
		if ( pair->fKey == key )
			break;

	if ( pair == 0 )
	{
		tDirIterParent	value;

		pair = new tMapPair( key, value );
		if ( fHead != 0 )
			pair->fNext = fHead;
		else
			fTail = pair;
		fHead = pair;
	}
	else if ( prev != 0 )
	{
		prev->fNext = pair->fNext;
		pair->fNext = fHead;
		fHead = pair;
		if ( fTail == pair )
			fTail = prev;
	}
	return pair->fValue;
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

// HYPOTHESIS: inline, as operator[] has it expanded.
inline tCountMap<tPathIterator,tPathIterParent,std::less<tPathIterator> >::tMapPair::tMapPair( tPathIterator &key, tPathIterParent &value ): fKey( key ), fValue( value )
{
	fNext = 0;
	fCount = 1;
}

// As the volume iterator map's.
// FUNCTION: STARFLEETOP 0x006220f0
template <>
tPathIterParent &tCountMap<tPathIterator,tPathIterParent,std::less<tPathIterator> >::operator[]( tPathIterator &key )
{
	tMapPair	*prev = 0;
	tMapPair	*pair;

	for ( pair = fHead; pair != 0; prev = pair, pair = pair->fNext )
		if ( pair->fKey == key )
			break;

	if ( pair == 0 )
	{
		tPathIterParent	value;

		pair = new tMapPair( key, value );
		if ( fHead != 0 )
			pair->fNext = fHead;
		else
			fTail = pair;
		fHead = pair;
	}
	else if ( prev != 0 )
	{
		prev->fNext = pair->fNext;
		pair->fNext = fHead;
		fHead = pair;
		if ( fTail == pair )
			fTail = prev;
	}
	return pair->fValue;
}

// FUNCTION: STARFLEETOP 0x00622260
// FUNCTION: STARFLEETOP 0x00622280
tCountMap<tPathIterator,tPathIterParent,std::less<tPathIterator> >::tMapPair::~tMapPair()
{
}

// HYPOTHESIS: inline, as operator[] has it expanded.
inline tCountMap<tVolume,twVolume,std::less<tVolume> >::tMapPair::tMapPair( tVolume &key, twVolume &value ): fKey( key ), fValue( value )
{
	fNext = 0;
	fCount = 1;
}

// As the volume iterator map's.
// FUNCTION: STARFLEETOP 0x006222b0
template <>
twVolume &tCountMap<tVolume,twVolume,std::less<tVolume> >::operator[]( tVolume &key )
{
	tMapPair	*prev = 0;
	tMapPair	*pair;

	for ( pair = fHead; pair != 0; prev = pair, pair = pair->fNext )
		if ( pair->fKey == key )
			break;

	if ( pair == 0 )
	{
		twVolume	value;

		pair = new tMapPair( key, value );
		if ( fHead != 0 )
			pair->fNext = fHead;
		else
			fTail = pair;
		fHead = pair;
	}
	else if ( prev != 0 )
	{
		prev->fNext = pair->fNext;
		pair->fNext = fHead;
		fHead = pair;
		if ( fTail == pair )
			fTail = prev;
	}
	return pair->fValue;
}

// FUNCTION: STARFLEETOP 0x00622540
// FUNCTION: STARFLEETOP 0x00622560
tCountMap<tVolume,twVolume,std::less<tVolume> >::tMapPair::~tMapPair()
{
}

// HYPOTHESIS: inline, as operator[] has it expanded.
inline tCountMap<tDir,twDir,std::less<tDir> >::tMapPair::tMapPair( tDir &key, twDir &value ): fKey( key ), fValue( value )
{
	fNext = 0;
	fCount = 1;
}

// As the volume iterator map's.
// MATCH-ONLY: the new head is stored in both arms; VC6 merges the two stores, but with one it gives
// this, the key and the constants other registers. The path map's below is the same.
// FUNCTION: STARFLEETOP 0x006225d0
template <>
twDir &tCountMap<tDir,twDir,std::less<tDir> >::operator[]( tDir &key )
{
	tMapPair	*prev = 0;
	tMapPair	*pair;

	for ( pair = fHead; pair != 0; prev = pair, pair = pair->fNext )
		if ( pair->fKey == key )
			break;

	if ( pair == 0 )
	{
		twDir	value;

		pair = new tMapPair( key, value );
		if ( fHead != 0 )
		{
			pair->fNext = fHead;
			fHead = pair;
		}
		else
		{
			fTail = pair;
			fHead = pair;
		}
	}
	else if ( prev != 0 )
	{
		prev->fNext = pair->fNext;
		pair->fNext = fHead;
		fHead = pair;
		if ( fTail == pair )
			fTail = prev;
	}
	return pair->fValue;
}

// FUNCTION: STARFLEETOP 0x006227e0
// FUNCTION: STARFLEETOP 0x00622800
tCountMap<tDir,twDir,std::less<tDir> >::tMapPair::~tMapPair()
{
}

// HYPOTHESIS: inline, as operator[] has it expanded.
inline tCountMap<tPath,twPath,std::less<tPath> >::tMapPair::tMapPair( tPath &key, twPath &value ): fKey( key ), fValue( value )
{
	fNext = 0;
	fCount = 1;
}

// As the directory map's.
// FUNCTION: STARFLEETOP 0x00622980
template <>
twPath &tCountMap<tPath,twPath,std::less<tPath> >::operator[]( tPath &key )
{
	tMapPair	*prev = 0;
	tMapPair	*pair;

	for ( pair = fHead; pair != 0; prev = pair, pair = pair->fNext )
		if ( pair->fKey == key )
			break;

	if ( pair == 0 )
	{
		twPath	value;

		pair = new tMapPair( key, value );
		if ( fHead != 0 )
		{
			pair->fNext = fHead;
			fHead = pair;
		}
		else
		{
			fTail = pair;
			fHead = pair;
		}
	}
	else if ( prev != 0 )
	{
		prev->fNext = pair->fNext;
		pair->fNext = fHead;
		fHead = pair;
		if ( fTail == pair )
			fTail = prev;
	}
	return pair->fValue;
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
