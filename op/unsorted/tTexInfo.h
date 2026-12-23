//	tTexInfo.h: tTexInfo, a texture of the software view (name from RTTI).

#ifndef tTexInfo_h
#define tTexInfo_h 1

#include "unsorted/tSysMemSurf.h"
#include "unsorted/tGLRgbQuad.h"

class tClut;

// The vtable is 0x007b9724, 22 slots: tSysMemSurf's with slots 0, 15 and 21 overridden. The
// destructor (0x006b1f80) ends in a call of tSysMemSurf's, and mSetPaletteEntries (0x006b2010)
// starts with one of tSysMemSurf's. Signatures and access are the SDK library's symbols.
class tTexInfo : public tSysMemSurf
{
public:
	tTexInfo();
	virtual ~tTexInfo();    // +0x00 0x006b1f60, the body is 0x006b1f80
	virtual unsigned char mSetPaletteEntries(unsigned long start, unsigned long count, const tGLRgbQuad* entries);    // +0x3c 0x006b2010
	virtual unsigned char mSetSurfaceDesc(const tGLPixFmt& format, unsigned int width, unsigned int height, long pitch, void* bits, const tGLRgbQuad* palette, unsigned int count);    // +0x54 0x006b20c0, returns 0

protected:
	unsigned char mSetProperties(int width, int height, const tGLRgbQuad* palette);    // 0x006b20d0

	// Its slot +0x148 (0x006b2280) builds a texture and calls mSetProperties.
	friend class tSWView3D;

public:
	unsigned char field_64;    // tSWView3D::mLoadTexture stores its last two arguments here
	unsigned char field_65;
	int field_68;    // the power of two of the width (mSetProperties)
	int field_6c;    // the width, also the pitch
	int field_70;    // the height
	unsigned char* field_74;    // the pixels, owned
	tClut* field_78;    // counted
};

// Inline: 0x006b2280 holds it expanded, after the operator new call.
inline tTexInfo::tTexInfo()
{
	field_18.mSetFormatPAL8();
	field_60 = new tGLRgbQuad[256];
	field_64 = 0;
	field_65 = 0;
	field_68 = 0;
	field_6c = 0;
	field_70 = 0;
	field_74 = 0;
	field_78 = 0;
}

// The allocation 0x006b2308 (operator new of 0x7c bytes) gives the size.
typedef char tTexInfo_size_is_0x7c[ sizeof( tTexInfo ) == 0x7c ? 1 : -1 ];
typedef char tTexInfo_field_78_is_0x78[ (int)&((tTexInfo *)0)->field_78 == 0x78 ? 1 : -1 ];

#endif // tTexInfo_h
