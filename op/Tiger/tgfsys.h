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

// HYPOTHESIS: a stand-in; the exe's type descriptors give tSession and tCookie no base class. Both
// vtables start with the same two entries (STARFLEETOP 0x00407c81, 0x00407c12), and the shared base
// gives the original's constructor and copy code; two separate classes do not yet.
class fn_CookieBase
{
public:
	enum { kInvalidCookie = 0xFFFFFFFF };

	fn_CookieBase() {}
	fn_CookieBase( int32u cookie ) { fCookie = cookie; }

	fn_CookieBase &operator=( const fn_CookieBase &other ) { fCookie = other.fCookie; return *this; }

	virtual iTruth	mValid( void )		{ return fCookie != kInvalidCookie; }
	virtual void	mInvalidate( void )	{ fCookie = kInvalidCookie; }

	// HYPOTHESIS: the cookie value; its original name is not recovered.
	int32u	fCookie;
};

class tSession: public fn_CookieBase
{
public:
	// HYPOTHESIS: the cookie is set in these bodies, after the vtable pointer, as the original
	// stores show. MATCH-ONLY: qualified so the store stays inline; the out-of-line override
	// (STARFLEETOP 0x00407c12) does the same, and a call to it costs twfsys two scores.
	tSession() { fn_CookieBase::mInvalidate(); }
	tSession( const tSession &other ) { *this = other; }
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
};

// A cookie with the session it belongs to, 16 bytes: the exe's copy (STARFLEETOP 0x00407c5b) takes
// both cookies and stores this class's vtable (0x00795840). The original stores the cookie after
// the session and before the tDir vtable pointer, as a base constructor body does once its own
// vtable store is overwritten.
class tCookie: public fn_CookieBase
{
public:
	tCookie();
	// Out of line in the exe (STARFLEETOP 0x00635770).
	tCookie( int32u cookie );
	tCookie( const tCookie &other );
	// MATCH-ONLY: the base of tDir's constructor from two cookies.
	tCookie( const fn_CookieBase &cookie, const fn_CookieBase &session ) { fCookie = cookie.fCookie; fSession.fn_CookieBase::operator=( session ); }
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

	tSession	fSession;	// +0x08
};

// The original also holds an instance of this constructor; unsorted/twPath.cpp emits it.
// MATCH-ONLY: qualified so the store stays inline, as in tSession's constructor.
// FUNCTION: STARFLEETOP 0x00621e50
inline tCookie::tCookie() { fn_CookieBase::mInvalidate(); }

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
	// MATCH-ONLY: a directory from its cookie and its session's, for the invalid parent
	// twVolume::mGetRoot (STARFLEETOP 0x006313e0) passes. The original's stores are those of a copied
	// local tDir, but with that the build leaves the session's constructor out of line there.
	tDir( const fn_CookieBase &cookie, const fn_CookieBase &session ): tCookie( cookie, session ) { fSession.fCookie = session.fCookie; }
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
// FUNCTION: STARFLEETOP 0x00633e80
inline tDir::tDir( const tDir &other ): tCookie( other ) { fSession = other.fSession; }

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
	// HYPOTHESIS: the body invalidates the session again, as tVolIterator::mFirst (STARFLEETOP
	// 0x0061f2f0) stores the invalid session cookie once more after the tVolume vtable pointer.
	tVolume() { fSession = tSession(); }
	// MATCH-ONLY: a second default form, without that store, as tgVolume::tgVolume (STARFLEETOP
	// 0x00622500) builds its volume cookie with the base's stores only. The argument is unused.
	tVolume( int ) {}
	// HYPOTHESIS: the copy assigns the session in its body, like tDir's, as the argument copy in
	// tVolIterator::mAdd (STARFLEETOP 0x0061f1d0) stores the session cookie after the tVolume
	// vtable pointer.
	tVolume( const tVolume &other ): tCookie( other ) { fSession = other.fSession; }

	virtual iTruth	mValid( void );

	tString	&mGetName( void );
	tString	mGetSortName( void );
	tDir	mGetRoot( void );
};

// HYPOTHESIS: a volume iterator cookie with its session, like tVolume: tSession::mAddCookie sets
// the session cookie at +0x0c.
class tVolIterator: public tCookie
{
public:
	tVolIterator() {}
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
// FUNCTION: STARFLEETOP 0x006345b0
inline tVolIterator::tVolIterator( const tVolIterator &other ): tCookie( other ) { fSession = other.fSession; }

// HYPOTHESIS: iterator cookies, like tSession; the cookie managers key on them as on the others.
// Their bodies are not recovered.

// HYPOTHESIS: a directory iterator cookie with its session, like tVolIterator:
// tSession::mAddCookie sets the session cookie at +0x0c.
class tDirIterator: public tCookie
{
public:
	tDirIterator() {}
	// HYPOTHESIS: the copy assigns the session in its body, like tVolIterator's, as
	// tQueue<tDirIterator>::push (STARFLEETOP 0x006200f0) stores the session cookie twice.
	tDirIterator( const tDirIterator &other );

	virtual iTruth	mValid( void );

	int32u	mAdd( tDir dir );
	tDir	mFirst( void );
	tDir	mNext( tDir dir );
};

inline tDirIterator::tDirIterator( const tDirIterator &other ): tCookie( other ) { fSession = other.fSession; }

// HYPOTHESIS: a path iterator cookie with its session, like tDirIterator.
class tPathIterator: public tCookie
{
public:
	tPathIterator() {}
	// MATCH-ONLY: a second copy form, which assigns the session in its body as tDirIterator's copy
	// does, for tQueue<tPathIterator>::push (STARFLEETOP 0x006201f0), which stores the session cookie
	// twice. As the copy constructor itself it costs twDir::mGetPathIterator its score. The second
	// argument is unused.
	tPathIterator( const tPathIterator &other, int ): tCookie( other ) { fSession = other.fSession; }

	virtual iTruth	mValid( void );

	int32u	mAdd( tPath path );
	tPath	mFirst( void );
	tPath	mNext( tPath path );
};

// HYPOTHESIS: twIORequest::mProcessRequest (STARFLEETOP 0x006340b0) calls the first virtual
// with the path by value, a zero and the bytes transferred; the names are not recovered.
class tPathCallback
{
public:
	virtual void	fn_006340b0_vfunction0( tPath path, int32u arg, int32u size );
};

#endif
