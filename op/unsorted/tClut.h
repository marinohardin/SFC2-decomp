//	tClut.h: tClut, a shared palette of the software 3D view with its shaded 16-bit colour ramps.
//	Names and signatures are the SDK library's symbols (?mNew@tClut@@SAPAV1@PBUtGLRgbQuad@@@Z at
//	0x006b1c30, ?mBuildRamps@tClut@@IAEXXZ at 0x006b1d00, ?mSetPixelFormat@tClut@@SAXABVtGLPixFmt@@@Z
//	at 0x006b1ee0; fPixFmt, fMasterList and fGamma by the same functions' references).

#ifndef tClut_h
#define tClut_h 1

#include <string.h>

#include "unsorted/tGLPixFmt.h"

// Size 0x4408: mNew allocates that much. It has no vtable. mNew returns the list's entry with the
// same 256 colours, counting a reference, or makes a new one: links it at the head of fMasterList,
// sets the count to 1, copies the colours and calls mBuildRamps. The constructor and the destructor
// are inlined everywhere (mNew; tTexInfo's destructor 0x006b1f80, 0x006b2010 and 0x006b20d0, which
// delete the entry when the count reaches 0).
class tClut
{
public:
	~tClut();
	static tClut *mNew( const tGLRgbQuad *param_1 );
	// Stores the format in fPixFmt when it differs and rebuilds every entry's ramps.
	static void mSetPixelFormat( const tGLPixFmt &param_1 );

	// The next entry of fMasterList
	tClut *field_0000;
	// 32 shades of the 256 colours in fPixFmt's format: mBuildRamps starts a colour at the last
	// shade (+0x3e04) and goes down 0x200 bytes a step while darkening it.
	unsigned short field_0004[0x20][0x100];
	tGLRgbQuad field_4004[0x100];
	// The reference count
	long field_4404;

protected:
	tClut( const tGLRgbQuad *param_1 );
	void mBuildRamps();

	static tGLPixFmt fPixFmt;    // 0x00c7c570
	static tClut *fMasterList;    // 0x00c7c5ac
	// HYPOTHESIS: 0x00884e84, read by mBuildRamps only, as the exponent of its three pow calls
	static float fGamma;

	// The span functions read the format's shifts and id directly (0x006aedb0 and 0x006b0320).
	friend unsigned int NativeColor( unsigned long param_1, unsigned long param_2, unsigned long param_3 );
	friend void Gouraud( int param_1, unsigned short *param_2, long param_3, long param_4, long param_5 );
};

inline tClut::tClut( const tGLRgbQuad *param_1 )
{
	field_0000 = fMasterList;
	fMasterList = this;
	field_4404 = 1;
	memcpy( field_4004, param_1, sizeof( field_4004 ) );
	mBuildRamps();
}

// Takes the entry off fMasterList.
inline tClut::~tClut()
{
	tClut *prev = 0;
	tClut *cur = fMasterList;
	while ( cur && cur != this )
	{
		prev = cur;
		cur = cur->field_0000;
	}
	if ( prev )
		prev->field_0000 = field_0000;
	else
		fMasterList = field_0000;
}

typedef char tClut_size_is_0x4408[ sizeof( tClut ) == 0x4408 ? 1 : -1 ];
typedef char tClut_field_4004_is_0x4004[ (int)&((tClut *)0)->field_4004 == 0x4004 ? 1 : -1 ];
typedef char tClut_field_4404_is_0x4404[ (int)&((tClut *)0)->field_4404 == 0x4404 ? 1 : -1 ];

#endif // tClut_h
