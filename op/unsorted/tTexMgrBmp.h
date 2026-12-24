//	tTexMgrBmp.h: tTexMgrBmp, a texture bitmap held by the texture handle table (tTexMgr).
//	Evidence:  RTTI (base tTexBmp), vftable 0x007b9138; original file unknown.

#ifndef tTexMgrBmp_h
#define tTexMgrBmp_h 1

#include "dmp3d/common/texBmp.h"

class tZipInfoMgr;

// MATCH-ONLY: defined here, not in texBmp.h, for mReadPCX's sake (see the declaration there).
inline tTexBmp::tTexBmp( void ) { mResetDataMembers(); }

// Size 0x14c: tTexMgr::mInit (0x006a0570) allocates that much. The vftable overrides slot 0
// (0x006a0460) and slot 5, the destructor, which is the implicit one.
class tTexMgrBmp : public tTexBmp
{
public:
	// Inlined into tTexMgr::mInit: tTexBmp's constructor, +0x148, the vftable, then +0x144.
	tTexMgrBmp( tZipInfoMgr *zipInfoMgr ) : field_148( zipInfoMgr ) { field_144 = 0; }

	virtual tBasicFile	*vfunction1( void );
	// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
	tTexMgrBmp			*fn_006a0740( unsigned int flags );

	// The reference count: tTexMgr::mNewTexBmp counts it up, mDeleteTexBmp down.
	long			field_144;
	// Slot 0 opens the file in this archive when there is one.
	tZipInfoMgr		*field_148;
};

typedef char tTexMgrBmp_size_is_0x14c[ sizeof( tTexMgrBmp ) == 0x14c ? 1 : -1 ];

#endif	// tTexMgrBmp_h
