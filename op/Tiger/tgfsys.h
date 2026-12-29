//	tgfsys.h: the Tiger file system's cookies: the session, the volume, directory and path
//	cookies, and their iterators, each a cookie value with the session it belongs to.
//
//	Declarations follow the layouts the exe's functions pin: tSession is a vtable pointer and the
//	cookie word, passed by value as eight bytes; tCookie adds the session.

#ifndef tgfsys_h
#define tgfsys_h

#pragma once

#include "Tiger/tbasic.h"

class tString;
class tDate;
class tVolume;
class tDir;
class tPath;
class tVolIterator;
class tDirIterator;
class tPathIterator;
class tPathCallback;

class tSession
{
public:
	enum { kInvalidCookie = 0xFFFFFFFF };

	tSession() { fCookie = kInvalidCookie; }
	tSession( const tSession &other );
	// HYPOTHESIS: declared in the class: with the compiler's implicit assignment,
	// tFSSession::mDuplicatePath (STARFLEETOP 0x0061ca60) calls it out of line where the original
	// copies the session cookie inline.
	tSession &operator=( const tSession &other ) { fCookie = other.fCookie; return *this; }

	// HYPOTHESIS: the session overrides the first virtual with an out-of-line copy (STARFLEETOP 0x00407c81).
	virtual iTruth	mValid( void );
	virtual void	mInvalidate( void );
	// MATCH-ONLY: tCookie's inline comparison, for the session too: unsorted/fn_00621000.cpp
	// instantiates tCookieManager<tSession,tFSSession>, whose members use it on their key.
	iTruth	operator!=( const tSession &other ) const	{ return fCookie != other.fCookie; }
	void	mAddCookie( tVolume &volume );
	void	mAddCookie( tDir &dir );
	void	mAddCookie( tPath &path );
	void	mAddCookie( tVolIterator &volIterator );
	void	mAddCookie( tDirIterator &dirIterator );
	void	mAddCookie( tPathIterator &pathIterator );

	// HYPOTHESIS: the cookie value; its original name is not recovered.
	int32u	fCookie;
};

// The exe's out-of-line instance; unsorted/fn_00620000.cpp emits it.
// MATCH-ONLY: TSESSION_COPY_MAY_THROW, set by Tiger/tgfsys.cpp alone, adds a throw that is never
// reached and leaves no code. Once VC6 has compiled this copy it knows that it throws nothing;
// tFSSession::mDuplicatePath (STARFLEETOP 0x0061ca60) was compiled without that knowledge, though
// functions before it call the copy too. How the original's file came to that is not recovered.
#ifdef TSESSION_COPY_MAY_THROW
#define TSESSION_COPY_THROW	if ( 0 ) throw 0;
#else
#define TSESSION_COPY_THROW
#endif
// FUNCTION: STARFLEETOP 0x006202e0
inline tSession::tSession( const tSession &other ) { *this = other; TSESSION_COPY_THROW }

// A cookie with the session it belongs to, 16 bytes: the exe's copy (STARFLEETOP 0x00407c5b) takes
// both cookies and stores this class's vtable (0x00795840). The original stores the cookie after
// the session and before the tDir vtable pointer, as a base constructor body does once its own
// vtable store is overwritten.
class tCookie
{
public:
	enum { kInvalidCookie = 0xFFFFFFFF };

	tCookie();
	// Out of line in the exe (STARFLEETOP 0x00635770).
	tCookie( int32u cookie );
	tCookie( const tCookie &other );
	// HYPOTHESIS: the copy takes the cookie and the session, and the derived copies assign the
	// session again: the copy tVolIterator::mFirst (STARFLEETOP 0x0061f2f0) returns stores the
	// session cookie both before and after the tVolume vtable pointer. Argument copies elsewhere
	// show the second store only.

	// HYPOTHESIS: out of line here, as tSession's are; the original's may be inline.
	virtual iTruth	mValid( void );
	virtual void	mInvalidate( void );
	// HYPOTHESIS: the third virtual (vtable +0x08), as tVolume::mGetSortName (STARFLEETOP
	// 0x0061d8b0) calls it on a map pair's key with the cookie searched for, and takes a true
	// result as a match.
	virtual iTruth	operator==( const tCookie &other ) const;
	// HYPOTHESIS: the fourth virtual (vtable +0x0c), an ordering of cookies by value.
	virtual iTruth	operator<( const tCookie &other ) const;
	// HYPOTHESIS: an inline comparison, as tVolume::mGetSortName's search takes the cookies'
	// difference as a truth value before testing it.
	iTruth	operator!=( const tCookie &other ) const	{ return fCookie != other.fCookie; }

	int32u		fCookie;	// +0x04
	tSession	fSession;	// +0x08
};

// The original also holds an instance of this constructor; unsorted/twPath.cpp emits it.
// FUNCTION: STARFLEETOP 0x00621e50
inline tCookie::tCookie() { fCookie = kInvalidCookie; }

// The original also holds an instance of the copy (0x00407c5b), claimed on this definition; the
// unit that emits it is the one UNITS.tsv gives the address (unsorted/tPath.cpp).
// FUNCTION: STARFLEETOP 0x00407c5b
inline tCookie::tCookie( const tCookie &other ) { fCookie = other.fCookie; fSession = other.fSession; }

// HYPOTHESIS: a directory cookie with its session, 16 bytes as tFileSession::mFileOpenDialog's
// default argument shows: a cookie and a session, both invalid when default constructed.
class tDir: public tCookie
{
public:
	tDir() {}
	// HYPOTHESIS: a constructor taking the session; tDirIterator::mFirst (STARFLEETOP 0x0061f690)
	// returns an empty tDir that stores the invalid session after the vtable pointer, while the
	// default arguments of tFSSession::mFileOpenDialog and mFileSaveDialog do not.
	tDir( int ) { fSession = tSession(); }
	// HYPOTHESIS: the copy assigns the session in its body, as the argument copy in
	// tFSSession::mFileOpenDialog stores the session cookie after the tDir vtable pointer.
	tDir( const tDir &other );

	virtual iTruth	mValid( void );

	tString	&mGetName( void );
	tVolume	mGetParentVol( void );
	tDir	mGetParentDir( void );
	int32u	mGetSize( void );
	iTruth	mExist( void );
	tPathIterator	mGetPathIterator( void );
	tDir	mGetNamedDir( tString &name );
	tPath	mGetNamedFile( tString &name );
	iTruth	mDelete( void );
};

// HYPOTHESIS: inline, as most callers expand it; the exe's out-of-line copy comes from a caller
// that does not (twDir::mGetDirIterator, STARFLEETOP 0x00632040), not yet recovered.
// MATCH-ONLY: a unit whose original calls that copy defines TDIR_OUT_OF_LINE_COPY.
#ifndef TDIR_OUT_OF_LINE_COPY
// FUNCTION: STARFLEETOP 0x00633e80
inline tDir::tDir( const tDir &other ): tCookie( other ) { fSession = other.fSession; }
#endif

// The callers expand the copies and the destructor in line, and the original also holds
// instances of them (0x00407c3a, 0x00407c5b, 0x00407c8b), claimed on the inline definitions
// here; one definition, the same in every unit, so every copy is a COMDAT any copy will do.
// HYPOTHESIS: a path cookie with its session like tDir, 16 bytes as tFileSession::mDuplicatePath's
// argument copy shows; twFileSystemPart::mGetAppPath (STARFLEETOP 0x0062e9f0) stores the invalid
// cookies of its local before the tPath vtable pointer, as a base constructor does.
class tPath: public tCookie
{
public:
	tPath() {}
	// HYPOTHESIS: a constructor taking the cookie, which hands it to tCookie's, like tVolume's.
	tPath( int32u cookie ): tCookie( cookie ) {}
	// HYPOTHESIS: the copy assigns the session in its body, like tDir's, as the original stores the
	// copied session cookie both before and after the tPath vtable pointer.
	tPath( const tPath &other );
	virtual ~tPath();

	virtual iTruth	mValid( void );

	tString	&mGetName( void );
	tDate	mGetDate( void );
	tDir	mGetParentDir( void );
	iTruth	mExist( void );
	int32u	mGetSize( void );
	iTruth	mCreate( void );
	iTruth	mDelete( void );
	int32u	mRead( void *buffer, int32u offset, int32u size, tPathCallback *callback );
	int32u	mWrite( void *buffer, int32u offset, int32u size, tPathCallback *callback );
	int32u	mFree( void );
};

// FUNCTION: STARFLEETOP 0x00407c3a
inline tPath::tPath( const tPath &other ): tCookie( other ) { fSession = other.fSession; }
// FUNCTION: STARFLEETOP 0x00407c8b
inline tPath::~tPath() {}

// HYPOTHESIS: a volume cookie with its session, like tDir: tSession::mAddCookie sets the session
// cookie at +0x0c.
class tVolume: public tCookie
{
public:
	tVolume() {}
	// HYPOTHESIS: a constructor taking the session, like tDir's: tVolIterator::mFirst (STARFLEETOP
	// 0x0061f2f0) returns an empty tVolume that stores the invalid session after the vtable
	// pointer, while tgVolume::tgVolume (STARFLEETOP 0x00622500) does not.
	tVolume( int ) { fSession = tSession(); }
	// HYPOTHESIS: a constructor taking the cookie, which hands it to tCookie's (STARFLEETOP
	// 0x00635770), as tFileSystemCookieManager::mMake (STARFLEETOP 0x006354c0) makes a new cookie.
	tVolume( int32u cookie ): tCookie( cookie ) {}
	// HYPOTHESIS: the copy assigns the session in its body, like tDir's, as the argument copy in
	// tVolIterator::mAdd (STARFLEETOP 0x0061f1d0) stores the session cookie after the tVolume
	// vtable pointer.
	tVolume( const tVolume &other );

	virtual iTruth	mValid( void );

	tString	&mGetName( void );
	tString	mGetSortName( void );
	tDir	mGetRoot( void );
};

// HYPOTHESIS: inline, as most callers expand it; the exe's out-of-line copy comes from callers
// that do not (twDir::mGetNamedDir, STARFLEETOP 0x00631b30), in Tiger/twfsys.cpp's range.
// MATCH-ONLY: a unit whose original calls that copy defines TVOLUME_OUT_OF_LINE_COPY.
#ifndef TVOLUME_OUT_OF_LINE_COPY
// FUNCTION: STARFLEETOP 0x00633e40
inline tVolume::tVolume( const tVolume &other ): tCookie( other ) { fSession = other.fSession; }
#endif

// HYPOTHESIS: a volume iterator cookie with its session, like tVolume: tSession::mAddCookie sets
// the session cookie at +0x0c.
class tVolIterator: public tCookie
{
public:
	tVolIterator() {}
	// HYPOTHESIS: a constructor taking the cookie, as tCookie's (STARFLEETOP 0x00635770);
	// tCookieManager<tVolIterator,tVolIterParent>::mMake (STARFLEETOP 0x006358e0) makes a new
	// cookie with an invalid session. tPath has it too.
	tVolIterator( int32u cookie ) { fCookie = cookie; }
	// HYPOTHESIS: the copy assigns the session in its body, like tDir's, as the original stores the
	// copied session cookie both before and after the tVolIterator vtable pointer.
	tVolIterator( const tVolIterator &other );

	virtual iTruth	mValid( void );

	int32u	mAdd( tVolume volume );
	tVolume	mFirst( void );
	tVolume	mNext( tVolume volume );
};

// HYPOTHESIS: inline, as tQueue<tVolIterator>::push (STARFLEETOP 0x0061fff0) expands it; the exe's
// out-of-line copy is one Tiger/twfsys.cpp emits.
// MATCH-ONLY: a unit whose original calls that copy defines TVOLITERATOR_OUT_OF_LINE_COPY.
#ifndef TVOLITERATOR_OUT_OF_LINE_COPY
// FUNCTION: STARFLEETOP 0x006345b0
inline tVolIterator::tVolIterator( const tVolIterator &other ): tCookie( other ) { fSession = other.fSession; }
#endif

// HYPOTHESIS: iterator cookies, like tSession; the cookie managers key on them as on the others.
// Their bodies are not recovered.

// HYPOTHESIS: a directory iterator cookie with its session, like tVolIterator:
// tSession::mAddCookie sets the session cookie at +0x0c.
class tDirIterator: public tCookie
{
public:
	tDirIterator() {}
	// HYPOTHESIS: a constructor taking the cookie, like tVolIterator's;
	// tCookieManager<tDirIterator,tDirIterParent>::mMake (STARFLEETOP 0x00635b40) makes a new
	// cookie with an invalid session.
	tDirIterator( int32u cookie ) { fCookie = cookie; }
	// HYPOTHESIS: the copy assigns the session in its body, like tVolIterator's, as
	// tQueue<tDirIterator>::push (STARFLEETOP 0x006200f0) stores the session cookie twice.
	tDirIterator( const tDirIterator &other );

	virtual iTruth	mValid( void );

	int32u	mAdd( tDir dir );
	tDir	mFirst( void );
	tDir	mNext( tDir dir );
};
// FUNCTION: STARFLEETOP 0x00635da0
inline tDirIterator::tDirIterator( const tDirIterator &other ): tCookie( other ) { fSession = other.fSession; }

// HYPOTHESIS: a path iterator cookie with its session, like tDirIterator.
class tPathIterator: public tCookie
{
public:
	tPathIterator() {}
	// HYPOTHESIS: a constructor taking the cookie, like tVolIterator's;
	// tCookieManager<tPathIterator,tPathIterParent>::mMake (STARFLEETOP 0x00635de0) makes a new
	// cookie with an invalid session.
	tPathIterator( int32u cookie ) { fCookie = cookie; }
	// HYPOTHESIS: the copy assigns the session in its body, like tDirIterator's, as
	// tQueue<tPathIterator>::push (STARFLEETOP 0x006201f0) stores the session cookie twice.
	tPathIterator( const tPathIterator &other );

	virtual iTruth	mValid( void );

	int32u	mAdd( tPath path );
	tPath	mFirst( void );
	tPath	mNext( tPath path );
};
// MATCH-ONLY: a unit whose original calls the out-of-line copy (unsorted/fn_00636000.cpp emits it)
// defines TPATHITERATOR_OUT_OF_LINE_COPY.
#ifndef TPATHITERATOR_OUT_OF_LINE_COPY
// FUNCTION: STARFLEETOP 0x00636040
inline tPathIterator::tPathIterator( const tPathIterator &other ): tCookie( other ) { fSession = other.fSession; }
#endif

// HYPOTHESIS: twIORequest::mProcessRequest (STARFLEETOP 0x006340b0) calls the first virtual
// with the path by value, a zero and the bytes transferred; the names are not recovered.
class tPathCallback
{
public:
	virtual void	fn_006340b0_vfunction0( tPath path, int32u arg, int32u size );
};

#endif
