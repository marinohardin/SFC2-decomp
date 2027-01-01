//	tTexBmpZip.h: tTexBmpZip, a texture bitmap read from a zip archive.
// Evidence:  RTTI (base tTexBmp), vftable 0x007a16b8; original file unknown.

#ifndef tTexBmpZip_h
#define tTexBmpZip_h 1

#include "dmp3d/common/texBmp.h"
#include "Tiger/tbasicfile.h"
#include "Tiger/tZipInfoMgr.h"

// The vftable overrides slot 0 (0x0040c7e7) and slot 5, the scalar deleting destructor
// (0x004b661b); the class's own destructor is the implicit one.
class tTexBmpZip : public tTexBmp
{
public:
	// body at 0x004b666e: inlines tTexBmp's constructor, then stores its argument at +0x144.
	tTexBmpZip( tZipInfoMgr *zipInfoMgr );

	virtual tBasicFile	*vfunction1( void );

	tZipInfoMgr		*field_144;
};

// HYPOTHESIS: 0x148 bytes: the constructor stores nothing past +0x144 (the RTTI class estimate
// says 0x14c).
typedef char tTexBmpZip_size_is_0x148[ sizeof( tTexBmpZip ) == 0x148 ? 1 : -1 ];

// Inlined into its callers (0x004b64b4).
#ifndef TEXBMPZIP_OUT_OF_LINE_CTOR	// MATCH-ONLY: the unit that writes 0x004b666e out
inline tTexBmpZip::tTexBmpZip( tZipInfoMgr *zipInfoMgr ) { field_144 = zipInfoMgr; }
#endif

// The original expands this in 0x004b64b4 and holds a copy; unsorted/tTexBmp.cpp emits the one
// claimed here.
// MATCH-ONLY: defined here, not in texBmp.h, as units that see only that header call it.
#ifndef TEXBMP_OUT_OF_LINE_DTOR	// MATCH-ONLY: the wrapper at 0x004b669e jumps to the destructor
// FUNCTION: STARFLEETOP 0x004b65f9
// FUNCTION: STARFLEETOP 0x004b6637
inline tTexBmp::~tTexBmp()
{
	tTexBmp::mDone();
}
#endif

#endif	// tTexBmpZip_h
