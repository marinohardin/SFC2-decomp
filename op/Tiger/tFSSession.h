//	tFSSession.h: the file system session and the objects its cookies resolve to: the iterator
//	parents, the file system part, and the platform volume, directory and path. tgfsys.cpp defines
//	them and unsorted/fn_00436000.cpp needs them complete for its cookie maps.
//
//	HYPOTHESIS: the original's headers for these classes are not recovered; this one holds the
//	single declaration both units need.

#ifndef tFSSession_h
#define tFSSession_h

#include "Tiger/tstring.h"
#include "Tiger/tgfsys.h"

// HYPOTHESIS: a date value returned by value, one signed 64-bit word, as twDir::mGetDate
// (STARFLEETOP 0x00631860) sign-extends both halves of the file time into it.
class tDate
{
public:
	__int64	f_00;
};

// tFileSession and eSpecialDir are declared in their own header, as tFile.cpp uses them too.
#include "Tiger/tFileSession.h"

// HYPOTHESIS: named by the exe through twVolume::mGetVolType's symbol; the enumerators are not
// recovered. mGetVolType maps removable to 0, fixed and RAM disks to 1, CD-ROM to 2, remote to 3.
enum eVolType
{
};


#include "unsorted/tQueue.h"

// HYPOTHESIS: the objects the iterator cookies resolve to; their layouts are not recovered.
// HYPOTHESIS: 0x28 bytes, as tVolIterator::mValid reads the map pair's count at +0x3c.
class tVolIterParent
{
public:
#ifdef TVOLITERPARENT_INLINE
	// MATCH-ONLY: tCountMap<tVolIterator,tVolIterParent>::operator[] (STARFLEETOP 0x00621ce0) has
	// both constructors expanded inline; only unsorted/twPath.cpp sets the switch.
	// HYPOTHESIS: the copy assigns to a default constructed parent. It is written word by word, as
	// with a whole assignment VC6 calls the list's and the iterator's out of line. Declared to throw
	// nothing, as the original has no cleanup for the list while the iterator is constructed.
	tVolIterParent() {}
	tVolIterParent( const tVolIterParent &other ) throw()
	{
		fVolumes.fHead = other.fVolumes.fHead;
		fVolumes.fTail = other.fVolumes.fTail;
		fVolumes.fCurrent = other.fVolumes.fCurrent;
		f_10.fCookie = other.f_10.fCookie;
		fn_00621ce0_assign( f_18, other.f_18 );
	}
	// MATCH-ONLY: the iterator's part of that assignment, through a pointer as the original has it.
	static void fn_00621ce0_assign( tVolIterator &to, const tVolIterator &from )
	{
		to.fCookie = from.fCookie;
		to.fSession.fCookie = from.fSession.fCookie;
	}
#else
	// Out of line in the exe (STARFLEETOP 0x0061ba50).
	tVolIterParent();
#endif

	int32u	mAdd( tVolume volume );
	// HYPOTHESIS: out of line, as tVolIterator::mNext (STARFLEETOP 0x0061f450) calls it with the
	// volume passed by value and returns its result.
	tVolume	mNext( tVolume volume );

	// HYPOTHESIS: two parents never compare equal, and mCookie sets the iterator's own cookie and
	// returns it, as tFSSession has them; tCookieManager<tVolIterator,tVolIterParent>::mMake
	// (STARFLEETOP 0x006358e0) has both expanded inline. It also copies the session, through an
	// accessor whose name is not recovered.
	iTruth	operator==( const tVolIterParent & ) const	{ return 0; }
	tSession	fn_006358e0_session( void )	{ return f_10; }
	tVolIterator	mCookie( tVolIterator &cookie )	{ f_18 = cookie; return f_18; }

	// HYPOTHESIS: the volumes iterated, a list at +0x00 holding the node last returned at +0x0c, as
	// tVolIterator::mFirst (STARFLEETOP 0x0061f2f0) sets it to the list's head; mAdd (STARFLEETOP
	// 0x006205a0) calls the list's add on this. Then the session at +0x10 and the iterator's own
	// cookie at +0x18, as the constructor builds them. The member names are not recovered.
	tQueueList<tVolume>		fVolumes;	// +0x00
	tSession				f_10;
	tVolIterator			f_18;
};

// HYPOTHESIS: 0x28 bytes, as tDirIterator::mValid reads the map pair's count at +0x3c.
class tDirIterParent
{
public:
#ifdef TVOLITERPARENT_INLINE
	// MATCH-ONLY: as tVolIterParent's, for tCountMap<tDirIterator,tDirIterParent>::operator[]
	// (STARFLEETOP 0x00621f00).
	tDirIterParent() {}
	tDirIterParent( const tDirIterParent &other ) throw()
	{
		fDirs.fHead = other.fDirs.fHead;
		fDirs.fTail = other.fDirs.fTail;
		fDirs.fCurrent = other.fDirs.fCurrent;
		f_10.fCookie = other.f_10.fCookie;
		fn_00621f00_assign( f_18, other.f_18 );
	}
	static void fn_00621f00_assign( tDirIterator &to, const tDirIterator &from )
	{
		to.fCookie = from.fCookie;
		to.fSession.fCookie = from.fSession.fCookie;
	}
#else
	// Out of line in the exe (STARFLEETOP 0x0061ba80, 0x00634f20).
	tDirIterParent();
#endif

	int32u	mAdd( tDir dir );
	// HYPOTHESIS: out of line, as tDirIterator::mNext (STARFLEETOP 0x0061f7f0) calls it with the
	// directory passed by value and returns its result, like tVolIterParent::mNext.
	tDir	mNext( tDir dir );

	// HYPOTHESIS: as tVolIterParent's; tCookieManager<tDirIterator,tDirIterParent>::mMake
	// (STARFLEETOP 0x00635b40) has all three expanded inline. The accessor's name is not recovered.
	iTruth	operator==( const tDirIterParent & ) const	{ return 0; }
	tSession	fn_00635b40_session( void )	{ return f_10; }
	tDirIterator	mCookie( tDirIterator &cookie )	{ f_18 = cookie; return f_18; }

	// HYPOTHESIS: the directories iterated at +0x00, then the session at +0x10 and the iterator's
	// own cookie at +0x18, as the constructor builds them. The member names are not recovered.
	tQueueList<tDir>	fDirs;		// +0x00
	tSession			f_10;
	tDirIterator		f_18;
};

// HYPOTHESIS: 0x28 bytes, as tPathIterator::mValid reads the map pair's count at +0x3c.
class tPathIterParent
{
public:
#ifdef TVOLITERPARENT_INLINE
	// MATCH-ONLY: as tVolIterParent's, for tCountMap<tPathIterator,tPathIterParent>::operator[]
	// (STARFLEETOP 0x006220f0).
	tPathIterParent() {}
	tPathIterParent( const tPathIterParent &other ) throw()
	{
		fPaths.fHead = other.fPaths.fHead;
		fPaths.fTail = other.fPaths.fTail;
		fPaths.fCurrent = other.fPaths.fCurrent;
		f_10.fCookie = other.f_10.fCookie;
		fn_006220f0_assign( f_18, other.f_18 );
	}
	static void fn_006220f0_assign( tPathIterator &to, const tPathIterator &from )
	{
		to.fCookie = from.fCookie;
		to.fSession.fCookie = from.fSession.fCookie;
	}
#else
	// Out of line in the exe (STARFLEETOP 0x0061bab0, 0x00634f50).
	tPathIterParent();
#endif

	int32u	mAdd( tPath path );
	// HYPOTHESIS: out of line, as tPathIterator::mFirst (STARFLEETOP 0x0061fa60) calls it on the
	// resolved parent and returns its result, where the volume and directory iterators have it
	// expanded inline.
	tPath	mFirst( void );
	// HYPOTHESIS: out of line, as tPathIterator::mNext (STARFLEETOP 0x0061fb60) calls it with the
	// path passed by value and returns its result, like tVolIterParent::mNext.
	tPath	mNext( tPath path );

	// HYPOTHESIS: as tVolIterParent's; tCookieManager<tPathIterator,tPathIterParent>::mMake
	// (STARFLEETOP 0x00635de0) has all three expanded inline. The accessor's name is not recovered.
	iTruth	operator==( const tPathIterParent & ) const	{ return 0; }
	tSession	fn_00635de0_session( void )	{ return f_10; }
	tPathIterator	mCookie( tPathIterator &cookie )	{ f_18 = cookie; return f_18; }

	// HYPOTHESIS: the paths iterated at +0x00, then the session at +0x10 and the iterator's own
	// cookie at +0x18, as the constructor builds them. The member names are not recovered.
	tQueueList<tPath>	fPaths;		// +0x00
	tSession			f_10;
	tPathIterator		f_18;
};

// HYPOTHESIS: the slots before mGetSpecialDir (vtable +0x24) are not recovered; these three are
// file system part methods named by the exe, placed to fill slots 6 to 8.
class tgFileSystemPart: public tPart
{
public:
	// FUNCTION: STARFLEETOP 0x00620fa0
	GenAbstractBinding( tgFileSystemPart );
#ifdef TGFILESYSTEMPART_INLINE_DESTRUCTOR
	// MATCH-ONLY: written out inline so that unsorted/twFileSystemPart.cpp expands it.
	virtual ~tgFileSystemPart() {}
#endif

	virtual tVolIterator	mGetVolIterator( tSession session ) = 0;
	virtual tVolume			mGetNamedVolume( tSession session, tString name ) = 0;
	virtual tPath			mGetAppPath( tSession session ) = 0;
	virtual tDir			mGetSpecialDir( tSession session, eSpecialDir dir ) = 0;
	// HYPOTHESIS: slot 10 (vtable +0x28), as tFSSession::mDuplicatePath calls it.
	virtual tPath			mDuplicatePath( tSession session, tPath path ) = 0;
	// HYPOTHESIS: slot 11 (vtable +0x2c), as tFSSession::mFileOpenDialog calls it.
	virtual tPath			mFileOpenDialog( tSession session, tString &prompt, tString &filter,
								tDir dir ) = 0;
	// HYPOTHESIS: slot 12 (vtable +0x30), as tFSSession::mFileSaveDialog calls it.
	virtual tPath			mFileSaveDialog( tSession session, tString &prompt, tString &filter,
								tDir dir ) = 0;
};

// HYPOTHESIS: the platform file system part, named by the exe's RTTI and symbols. It adds no
// member (0x8 bytes, a vtable pointer and the word tPart's constructor clears) and is the global
// instance at 0x00905a20, built by STARFLEETOP 0x004350a9. Its vtable at 0x00798890 places the
// seven part methods in slots 6 to 12, in tgFileSystemPart's order, then these two in slots 13
// and 14: the exe's symbols for STARFLEETOP 0x00630cf0 and 0x00630d70.
class twFileSystemPart: public tgFileSystemPart
{
public:
#ifdef PART_GLOBAL_OBJECT
	// MATCH-ONLY: tPart's virtuals, declared only in a unit that defines a global object
	// of the class.
	virtual iTruth mIsValid( void );
	virtual iTruth mIsReady( void );
	virtual void mActivate( void );
	virtual void mDeactivate( void );
#endif
	twFileSystemPart();
	virtual ~twFileSystemPart();

	virtual tVolIterator	mGetVolIterator( tSession session );
	virtual tVolume			mGetNamedVolume( tSession session, tString name );
	virtual tPath			mGetAppPath( tSession session );
	virtual tDir			mGetSpecialDir( tSession session, eSpecialDir dir );
	virtual tPath			mDuplicatePath( tSession session, tPath path );
	virtual tPath			mFileOpenDialog( tSession session, tString &prompt, tString &filter,
								tDir dir );
	virtual tPath			mFileSaveDialog( tSession session, tString &prompt, tString &filter,
								tDir dir );
	virtual tPath			mPathFromWinString( tSession session, tString name );
	virtual tString			mWinStringFromPath( tPath path );
};

class tFSSession
{
	friend class tFileSession;
	friend class tSession;

public:
	tFSSession();
#ifdef TFSSESSION_COPY_THROWS_NOTHING
	// MATCH-ONLY: tCountMap<tSession,tFSSession>::operator[] (STARFLEETOP 0x00621ba0) has no
	// cleanup for a new pair whose copy throws; only unsorted/twPath.cpp sets the switch.
	tFSSession( const tFSSession &other ) throw();
#else
	tFSSession( const tFSSession &other );
#endif
	virtual ~tFSSession();

	// HYPOTHESIS: two sessions never compare equal, as the searches of
	// tCookieManager<tSession,tFSSession>::mMake (STARFLEETOP 0x00621250) read each item and go on.
	iTruth	operator==( const tFSSession & ) const	{ return 0; }

	// HYPOTHESIS: sets the session's own cookie and returns it, as tgVolume::mCookie does the
	// volume's; inline in tCookieManager<tSession,tFSSession>::mMake, which drops the result but
	// leaves three of the queues' assignments out of line only with it.
	tSession	mCookie( tSession &cookie )	{ f_54 = cookie; return f_54; }

	tVolume	mGetNamedVolume( tString &name );
	tPath	mGetAppPath( void );
	tPath	mDuplicatePath( tPath path );
	tPath	mFileOpenDialog( tString &prompt, tString &filter, tDir dir );
	tPath	mFileSaveDialog( tString &prompt, tString &filter, tDir dir = tDir() );
	tDir	mGetSpecialDir( eSpecialDir dir )
	{
		return BindPart( tgFileSystemPart )->mGetSpecialDir( fSession, dir );
	}

protected:
	void	mSession( tSession session );

	// HYPOTHESIS: size 0x5c from the allocation in tFileSession::tFileSession; the session at
	// +0x4c is the one tFileSession::mGetSpecialDir passes to the file system part. The queue
	// types follow the vtables tFSSession::tFSSession stores; the one at +0x10 is not named by the
	// exe and is taken to hold directories.
	tQueue<tVolume>			f_04;
	tQueue<tDir>			f_10;
	tQueue<tPath>			f_1c;
	tQueue<tVolIterator>	f_28;
	tQueue<tDirIterator>	f_34;
	tQueue<tPathIterator>	f_40;
	tSession	fSession;	// +0x4c
	tSession	f_54;
};

// The platform-independent volume twVolume derives from, named by the exe's RTTI. Its vtable
// (0x007b679c) has eleven slots: the name, eight the platform class fills in and the two
// comparisons of the names. The slots' order is twVolume's vtable (0x007b676c).
class tgVolume
{
public:
	// The constructors (STARFLEETOP 0x00622500 and 0x00634dd0) and the assignment (0x00636b80) are
	// named by the exe's symbols; the assignment goes member by member.
	tgVolume();
	tgVolume( const tString &name );
#ifdef TWVOLUME_CONSTRUCTOR
	// MATCH-ONLY: the inline twin of that constructor (0x00634dd0), for Tiger/twfsys.cpp alone:
	// WinParseVolume (STARFLEETOP 0x0062efe0) has it expanded, where mGetVolIterator calls it.
	tgVolume( const tString &name, fn_eInlineTwin )	{ f_04 = name; }
#endif
	tgVolume	&operator=( const tgVolume &other );

	virtual tString	&mGetName( void );
	virtual tString	mGetSortName( void ) = 0;
	virtual int32u	mGetClusterSize( void ) = 0;
	virtual int32u	mGetTotalClusters( void ) = 0;
	virtual int32u	mGetFreeClusters( void ) = 0;
	virtual eVolType	mGetVolType( void ) = 0;
	virtual iTruth	mIsEjectable( void ) = 0;
	// HYPOTHESIS: the eighth slot's signature is not recovered.
	virtual void	fn_twVolume_slot7( void ) = 0;
	virtual tDir	mGetRoot( void ) = 0;
	virtual iTruth	operator==( const tgVolume &other ) const;
	virtual iTruth	operator<( const tgVolume &other ) const;

	// Sets the volume's own cookie (+0x34) and returns it (STARFLEETOP 0x00634e50).
	tVolume	mCookie( tVolume &cookie );
	// HYPOTHESIS: the session, as tVolIterParent hands it to tCookieManager's mMake.
	tSession	fn_006358e0_session( void )	{ return f_2c; }

	// The name, which mGetName returns and the comparisons compare; the session, built by the
	// constructors; and the volume's own cookie, which twVolume::mGetRoot passes to the root
	// directory as its parent volume. The member names are not recovered.
	tString		f_04;
	tSession	f_2c;
	tVolume		f_34;
};
typedef char tgVolume_size_is_0x44[ sizeof( tgVolume ) == 0x44 ? 1 : -1 ];

// The exe's out-of-line instance; unsorted/twPath.cpp emits it.
// FUNCTION: STARFLEETOP 0x00622500
inline tgVolume::tgVolume() {}

// The platform volume: 0x94 bytes, as tVolume::mValid reads the volume map pair's count at +0xa8.
class twVolume: public tgVolume
{
public:
	virtual tString	mGetSortName( void );
	virtual int32u	mGetClusterSize( void );
	virtual int32u	mGetTotalClusters( void );
	virtual int32u	mGetFreeClusters( void );
	virtual eVolType	mGetVolType( void );
	virtual iTruth	mIsEjectable( void );
	virtual void	fn_twVolume_slot7( void );
	virtual tDir	mGetRoot( void );

#ifdef TWVOLUME_CONSTRUCTOR
	// MATCH-ONLY: declared for Tiger/twfsys.cpp alone, as the units that build empty volumes take
	// the compiler's own default constructor.
	// HYPOTHESIS: the volume's label and its root path, as twFileSystemPart::mGetVolIterator
	// (STARFLEETOP 0x0062e1c0) has it expanded: the sort name is the name with the root appended.
	twVolume() {}
	twVolume( const tString &name, const tString &root ): tgVolume( name )
	{
		f_6c = root;
		f_44 = f_04 + f_6c;
	}
	// MATCH-ONLY: the same constructor over tgVolume's inline twin, as WinParseVolume (STARFLEETOP
	// 0x0062efe0) has both expanded.
	twVolume( const tString &name, const tString &root, fn_eInlineTwin twin ): tgVolume( name, twin )
	{
		f_6c = root;
		f_44 = f_04 + f_6c;
	}
#endif
#ifdef TWVOLUME_COPY_INLINE
	// MATCH-ONLY: tCountMap<tVolume,twVolume>::operator[] (STARFLEETOP 0x006222b0) has both
	// constructors expanded inline; only unsorted/twPath.cpp sets the switch.
	// HYPOTHESIS: the copy assigns to a default constructed volume, like twPath's and twDir's.
	// The cookie is assigned as a tCookie, as the original folded tVolume's assignment into
	// tCookie's (STARFLEETOP 0x00636080), the one that is claimed.
	twVolume() {}
	twVolume( const twVolume &other )
	{
		f_04 = other.f_04;
		f_2c = other.f_2c;
		(tCookie &)f_34 = other.f_34;
		f_6c = other.f_6c;
		f_44 = other.f_44;
	}
#endif

	// Not virtual: compares the sort names and the sessions (STARFLEETOP 0x00635790).
	iTruth	operator==( const twVolume &other ) const;

	// The sort name, which mGetSortName returns.
	tString	f_44;
	// HYPOTHESIS: the volume's root path, which mGetClusterSize hands to the system.
	tString	f_6c;
};
typedef char twVolume_size_is_0x94[ sizeof( twVolume ) == 0x94 ? 1 : -1 ];

// HYPOTHESIS: the platform directory and path objects; their layouts are not recovered.

// The platform-independent directory twDir derives from, named by the exe's symbols: it defines
// mGetName (STARFLEETOP 0x006211c0), mGetParentVol (0x006211d0) and mGetParentDir (0x00621210),
// and the copy constructor of twDir (0x00622870) stores its vtable once the members up to +0x54
// are built. HYPOTHESIS: the slots it does not define are pure, as in tgVolume.
class tgDir
{
public:
	// HYPOTHESIS: inline, as twDir's copy constructor (STARFLEETOP 0x00622870) has it expanded;
	// the volume cookie is built with the base's stores only, as in tgVolume::tgVolume.
	tgDir();
	// Named by the exe's symbol, STARFLEETOP 0x00635050.
	tgDir( const tString &name, tVolume volume, tDir parent );
	// Named by the exe's symbol, STARFLEETOP 0x00636bb0.
	tgDir	&operator=( const tgDir &other );

	// HYPOTHESIS: the first virtual, as tDir::mGetName (STARFLEETOP 0x0061dbf0) calls it through
	// the vtable's first slot on the resolved directory.
	virtual tString	&mGetName( void );
	virtual tString	mGetSortName( void ) = 0;
	// HYPOTHESIS: the third virtual (vtable +0x08), as tDir::mGetParentVol (STARFLEETOP
	// 0x0061dd00) calls it through that slot on the resolved directory.
	virtual tVolume	mGetParentVol( void );
	// HYPOTHESIS: the fourth virtual (vtable +0x0c), as tDir::mGetParentDir (STARFLEETOP
	// 0x0061de20) calls it through that slot on the resolved directory.
	virtual tDir	mGetParentDir( void );
	virtual tDate	mGetDate( void ) = 0;
	virtual int32u	mGetSize( void ) = 0;
	virtual iTruth	mExist( void ) = 0;
	virtual tDirIterator	mGetDirIterator( void ) = 0;
	virtual tPathIterator	mGetPathIterator( void ) = 0;
	virtual tDir	mGetNamedDir( tString &name ) = 0;
	virtual tPath	mGetNamedFile( tString &name ) = 0;
	virtual iTruth	mCreate( void ) = 0;
	virtual iTruth	mDelete( void ) = 0;

	// HYPOTHESIS: sets the directory's own cookie and returns it, as tgVolume::mCookie and
	// tgPath::mCookie do; inline, as twVolume::mGetRoot (STARFLEETOP 0x006313e0) has it expanded.
	tDir	mCookie( tDir &cookie )	{ f_54 = cookie; return f_54; }
	// HYPOTHESIS: the session, as tVolIterParent hands it to tCookieManager's mMake.
	tSession	fn_006358e0_session( void )	{ return f_4c; }

	// HYPOTHESIS: the parent volume at +0x04 and the parent directory at +0x14, as
	// twDir::mMakeFullPath (STARFLEETOP 0x006315d0) reads them; the name at +0x24; the session at
	// +0x4c, built by the constructors; and the directory's own cookie at +0x54. The member names
	// are not recovered.
	tVolume		f_04;
	tDir		f_14;
	tString		f_24;
	tSession	f_4c;
	tDir		f_54;
};

inline tgDir::tgDir() {}


// HYPOTHESIS: 0xb4 bytes, as tDir::mValid reads the directory map pair's count at +0xc8.
class twDir: public tgDir
{
public:
	// HYPOTHESIS: the second virtual, as twVolume has its mGetSortName there.
	virtual tString	mGetSortName( void );
	// HYPOTHESIS: the fifth slot, by the exe's symbol for twDir::mGetDate (STARFLEETOP 0x00631860).
	virtual tDate	mGetDate( void );
	// HYPOTHESIS: the sixth virtual (vtable +0x14), as tDir::mGetSize (STARFLEETOP 0x0061df40)
	// calls it through that slot on the resolved directory.
	virtual int32u	mGetSize( void );
	// HYPOTHESIS: the seventh virtual (vtable +0x18), as tDir::mExist (STARFLEETOP 0x0061e050)
	// calls it through that slot on the resolved directory.
	virtual iTruth	mExist( void );
	// The eighth slot, by the exe's symbol for twDir::mGetDirIterator (STARFLEETOP 0x00632040).
	virtual tDirIterator	mGetDirIterator( void );
	// HYPOTHESIS: the ninth virtual (vtable +0x20), as tDir::mGetPathIterator (STARFLEETOP
	// 0x0061e160) calls it through that slot on the resolved directory.
	virtual tPathIterator	mGetPathIterator( void );
	// HYPOTHESIS: the tenth virtual (vtable +0x24), as tDir::mGetNamedDir (STARFLEETOP
	// 0x0061e280) calls it through that slot on the resolved directory.
	virtual tDir	mGetNamedDir( tString &name );
	// HYPOTHESIS: the eleventh virtual (vtable +0x28), as tDir::mGetNamedFile (STARFLEETOP
	// 0x0061e3a0) calls it through that slot on the resolved directory.
	virtual tPath	mGetNamedFile( tString &name );
	// The twelfth slot, by the exe's symbol for twDir::mCreate (STARFLEETOP 0x00632d30).
	virtual iTruth	mCreate( void );
	// HYPOTHESIS: the thirteenth virtual (vtable +0x30), as tDir::mDelete (STARFLEETOP 0x0061e5c0)
	// calls it through that slot on the resolved directory.
	virtual iTruth	mDelete( void );

	// HYPOTHESIS: out of line, as tDir::mGetNamedFile calls both on the default value its inline
	// map lookup builds.
#ifdef TWDIR_CONSTRUCTOR_INLINE
	// MATCH-ONLY: tCountMap<tDir,twDir>::operator[] (STARFLEETOP 0x006225d0) has the constructor
	// expanded inline; only unsorted/twPath.cpp sets the switch.
	twDir() { f_8c = ""; }
#else
	twDir();
#endif
	// HYPOTHESIS: the name, the parent volume and the parent directory, as twVolume::mGetRoot
	// (STARFLEETOP 0x006313e0) passes them; the argument names are not recovered.
	twDir( const tString &name, tVolume volume, tDir parent );
	// Named by the exe's symbols, STARFLEETOP 0x00622870 (the copy constructor) and 0x00636770
	// (the comparison, which returns a byte).
	twDir( const twDir &other );
#ifdef TWDIR_COPY_TWIN
	// MATCH-ONLY: the inline twin of that copy constructor (0x00622870), for
	// unsorted/fn_00622000.cpp alone: the directory map pair's constructor (STARFLEETOP
	// 0x00622f20) has it expanded.
	twDir( const twDir &other, fn_eInlineTwin )
	{
		f_04 = other.f_04;
		f_14 = other.f_14;
		f_24 = other.f_24;
		f_54 = other.f_54;
		f_8c = other.f_8c;
		f_64 = other.f_64;
	}
#endif
	iTruth	operator==( const twDir &other );


protected:
	void	mMakeFullPath( void );

public:
	// The sort name, which mGetSortName returns, and HYPOTHESIS: the full path mMakeFullPath
	// (STARFLEETOP 0x006315d0) builds from the name.
	tString	f_64;
	tString	f_8c;
};
typedef char twDir_size_is_0xb4[ sizeof( twDir ) == 0xb4 ? 1 : -1 ];

// HYPOTHESIS: the platform-independent path twPath derives from, named by the exe's RTTI. mGetName
// (STARFLEETOP 0x006214a0) returns the string at +0x14, so the vtable pointer, the directory and
// the name are its own; its other virtuals are not recovered, so twPath declares those slots.
// mCookie (STARFLEETOP 0x00634ea0) is named by the exe's symbol.
class tgPath
{
public:
	// HYPOTHESIS: the first virtual, as tPath::mGetName (STARFLEETOP 0x0061e6d0) calls it through
	// the vtable's first slot on the resolved path.
	virtual tString	&mGetName( void );
	// HYPOTHESIS: the second and third virtuals, in twPath's slot order; mGetParentDir is named by
	// the table for STARFLEETOP 0x006214b0.
	virtual tString	mGetSortName( void ) = 0;
	virtual tDir	mGetParentDir( void );
	tgPath() {}
	// Named by the exe's symbol, STARFLEETOP 0x006351e0.
	tgPath( const tString &name, tDir dir );
	tPath	mCookie( tPath &cookie );
	// HYPOTHESIS: the session, as tVolIterParent hands it to tCookieManager's mMake.
	tSession	fn_006358e0_session( void )	{ return f_3c; }
	// Named by the exe's symbol, STARFLEETOP 0x00636c00.
	tgPath	&operator=( const tgPath &other );

	// HYPOTHESIS: the directory the path lies in at +0x04, the name at +0x14, the session at +0x3c
	// and the path's own cookie at +0x44, as in tgDir: the assignment copies them, and of the
	// session's eight bytes only the cookie word.
	tDir	f_04;
	tString	f_14;
	tSession	f_3c;
	tPath	f_44;
};

// HYPOTHESIS: 0xac bytes, as tPath::mValid reads the path map pair's count at +0xc0.
class twPath: public tgPath
{
public:
	// The second slot, by the exe's symbol for twPath::mGetSortName (STARFLEETOP 0x00633260).
	virtual tString	mGetSortName( void );
	// HYPOTHESIS: the third virtual (vtable +0x08), as tPath::mGetParentDir (STARFLEETOP
	// 0x0061e900) calls it through that slot on the resolved path.
	virtual tDir	mGetParentDir( void );
	// HYPOTHESIS: the fourth virtual (vtable +0x0c), as tPath::mGetDate (STARFLEETOP 0x0061e7e0)
	// calls it through that slot on the resolved path.
	virtual tDate	mGetDate( void );
	// HYPOTHESIS: the fifth virtual (vtable +0x10), as tPath::mExist (STARFLEETOP 0x0061ea20)
	// calls it through that slot on the resolved path.
	virtual iTruth	mExist( void );
	// HYPOTHESIS: the sixth virtual (vtable +0x14), as tPath::mGetSize (STARFLEETOP 0x0061eb30)
	// calls it through that slot on the resolved path.
	virtual int32u	mGetSize( void );
	// HYPOTHESIS: the seventh virtual (vtable +0x18), as tPath::mCreate (STARFLEETOP 0x0061ec40)
	// calls it through that slot on the resolved path.
	virtual iTruth	mCreate( void );
	// HYPOTHESIS: the eighth virtual (vtable +0x1c), as tPath::mDelete (STARFLEETOP 0x0061ed50)
	// calls it through that slot on the resolved path.
	virtual iTruth	mDelete( void );
	// HYPOTHESIS: the ninth virtual (vtable +0x20), as its body follows mDelete's; the name is
	// the exe's symbol for STARFLEETOP 0x00633700, and the tenth (+0x24) is the exe's symbol for
	// STARFLEETOP 0x00633770, the eleventh (+0x28) for 0x00633850 and the twelfth (+0x2c) for 0x006338c0.
	virtual iTruth	mLock( void );
	virtual iTruth	mLock( iTruth lock );
	virtual iTruth	mHide( void );
	virtual iTruth	mHide( iTruth hide );
	// HYPOTHESIS: the thirteenth virtual (vtable +0x30), as tPath::mRead (STARFLEETOP 0x0061ee60)
	// calls it through that slot on the resolved path.
	virtual int32u	mRead( void *buffer, int32u offset, int32u size, tPathCallback *callback );
	// HYPOTHESIS: the fourteenth virtual (vtable +0x34), as tPath::mWrite (STARFLEETOP 0x0061ef90)
	// calls it through that slot on the resolved path.
	virtual int32u	mWrite( void *buffer, int32u offset, int32u size, tPathCallback *callback );
	// HYPOTHESIS: the fifteenth virtual (vtable +0x38), as tPath::mFree (STARFLEETOP 0x0061f0c0)
	// calls it through that slot on the resolved path.
	virtual int32u	mFree( void );
	// HYPOTHESIS: the sixteenth virtual, as its body follows mFree's; named by the exe's symbol.
	virtual iTruth	mExec( tString &args );

	// HYPOTHESIS: out of line, as twDir::mGetNamedFile (STARFLEETOP 0x00631d30) calls it with the
	// name and the directory the path lies in; ~twPath is expanded inline there.
	twPath( const tString &name, tDir dir );
	// HYPOTHESIS: inline, as twDir::mGetPathIterator (STARFLEETOP 0x00632700) has it expanded:
	// the twPath vtable store, the call to mFree and the members' destructors.
	~twPath();
#ifdef TWPATH_CONSTRUCTOR
	// MATCH-ONLY: declared for unsorted/twPath.cpp alone, as no other unit builds an empty path.
	// HYPOTHESIS: an empty path has no open file, as tCountMap<tPath,twPath>::operator[]
	// (STARFLEETOP 0x00622980) has it expanded.
	twPath()
	{
		f_a4 = (void *)-1;
		f_a8 = 0;
	}
#endif
	// Named by the exe's symbol, STARFLEETOP 0x00622c40.
	twPath( const twPath &other );
	// Named by the exe's symbol (STARFLEETOP 0x00636a90): compares the strings at +0x54 and the
	// words at +0x40.
	iTruth	operator==( const twPath &other );

	// HYPOTHESIS: protected, by the exe's symbol, with twIORequest::mProcessRequest (STARFLEETOP
	// 0x006340b0) calling it as a friend.
	friend class twIORequest;
protected:
	void	mEnsureFileClosed( void );
	void	mMakeFullPath( void );

public:

	// HYPOTHESIS: the strings at +0x54 and +0x7c, the file handle at +0xa4 and its count at +0xa8
	// are read by the inline destructor only.
	tString	f_54;
	tString	f_7c;
	void	*f_a4;
	int32	f_a8;
};

// The exe's out-of-line instance; unsorted/twPath.cpp emits it.
// FUNCTION: STARFLEETOP 0x006215f0
inline twPath::~twPath() { mFree(); }

#endif
