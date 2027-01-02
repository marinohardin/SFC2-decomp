//	tFSCookiePart.h: tFSCookiePart, the part that holds the file system's cookie managers, and the
//	manager template it holds.
// Evidence:  RTTI (base tPart), vftable 0x007986e4; tgfsys.cpp binds the part.
//
//	HYPOTHESIS: the original's header for these classes is not recovered.

#ifndef tFSCookiePart_h
#define tFSCookiePart_h

// tsay.h carries tpart.h and the part binding macros.
#include "Tiger/tsay.h"
#include "Tiger/tFSSession.h"
#include "Tiger/tCountMap.h"

template <class tVolumeType, class tDirType, class tPathType>
class tFileSystemCookieManager
{
public:
	// Out of line in the exe (STARFLEETOP 0x00435c66).
	tFileSystemCookieManager();
	// Virtual: the constructor stores the class's vftable (STARFLEETOP 0x0079934c).
	virtual ~tFileSystemCookieManager();
	tFSSession	*mResolve( tSession &session );
	// Out of line in the exe (STARFLEETOP 0x006354c0).
	tVolume	mMake( tVolumeType &volume );
	// Out of line in the exe (STARFLEETOP 0x006357d0), as twDir::mGetPathIterator calls it.
	tPath	mMake( tPathType &path );
	// HYPOTHESIS: the directory overload, which twDir::mGetDirIterator (STARFLEETOP 0x00632040) has
	// expanded inline: the count is raised, then the manager makes the cookie.
	tDir	mMake( tDirType &dir )			{ f_04++; return fDirCookies.mMake( dir ); }

	// HYPOTHESIS: the iterator parents' overloads, as the same two functions have them.
	tDirIterator	mMake( tDirIterParent &parent )	{ f_04++; return fDirIterCookies.mMake( parent ); }
	tPathIterator	mMake( tPathIterParent &parent )	{ f_04++; return fPathIterCookies.mMake( parent ); }

	// HYPOTHESIS: each removal lowers the count tFileSession::tFileSession raises, then removes the
	// cookie from its manager, as tFSSession::~tFSSession has them; these overloads are not named
	// by the exe.
	void mRemove( tVolume &cookie )			{ f_04--; fVolumeCookies.mRemove( cookie ); }	void mRemove( tDir &cookie )			{ f_04--; fDirCookies.mRemove( cookie ); }
	void mRemove( tPath &cookie )			{ f_04--; fPathCookies.mRemove( cookie ); }
	void mRemove( tVolIterator &cookie )	{ f_04--; fVolIterCookies.mRemove( cookie ); }
	void mRemove( tDirIterator &cookie )	{ f_04--; fDirIterCookies.mRemove( cookie ); }
	void mRemove( tSession &cookie )		{ f_04--; fSessionCookies.mRemove( cookie ); }
	void mRemove( tPathIterator &cookie )	{ f_04--; fPathIterCookies.mRemove( cookie ); }

	// HYPOTHESIS: f_04 is the count tFileSession::tFileSession raises, after the vftable pointer.
	// The managers follow the offsets tFSSession::~tFSSession removes through; the member names are
	// not recovered.
	int32u										f_04;
	tCookieManager<tVolume,tVolumeType>			fVolumeCookies;		// +0x08
	tCookieManager<tDir,tDirType>				fDirCookies;		// +0xc10
	tCookieManager<tPath,tPathType>				fPathCookies;		// +0x1818
	tCookieManager<tSession,tFSSession>			fSessionCookies;	// +0x2420
	tCookieManager<tVolIterator,tVolIterParent>	fVolIterCookies;	// +0x3028
	tCookieManager<tDirIterator,tDirIterParent>	fDirIterCookies;	// +0x3c30
	tCookieManager<tPathIterator,tPathIterParent>	fPathIterCookies;	// +0x4838
};

class tFSCookiePart: public tPart
{
public:
	// FUNCTION: STARFLEETOP 0x006217a0
	GenAbstractBinding( tFSCookiePart );

	virtual ~tFSCookiePart( void );
	virtual void mDeactivate( void );
	// HYPOTHESIS: the overrides of tPart's pure members; the part is a global (0x00905b00), so
	// the class is not abstract. Their bodies are not claimed here.
	virtual iTruth mIsValid( void );
	virtual iTruth mIsReady( void );
	virtual void mActivate( void );

	// HYPOTHESIS: deletes the request queue manager; it sits in the vftable's slot 5.
	void fn_00434e14( void );

	tFileSystemCookieManager<twVolume,twDir,twPath>	fFSCookies;		// +0x0c
};

// HYPOTHESIS: 0x544c bytes, from the member offsets above (seven 0xc08-byte managers after the
// two counts, from +0x0c).
typedef char tFSCookiePart_size_is_0x544c[ sizeof( tFSCookiePart ) == 0x544c ? 1 : -1 ];

// Specialized in unsorted/fn_00635360.cpp (STARFLEETOP 0x00635b40 and 0x00635de0).
template<> tDirIterator tCookieManager<tDirIterator,tDirIterParent>::mMake( tDirIterParent &item );
template<> tPathIterator tCookieManager<tPathIterator,tPathIterParent>::mMake( tPathIterParent &item );

// Specialized in unsorted/fn_00435C0F.cpp (STARFLEETOP 0x00435cf2).
template<> tFileSystemCookieManager<twVolume,twDir,twPath>::~tFileSystemCookieManager();

#endif	// tFSCookiePart_h
