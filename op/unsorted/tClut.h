//	tClut.h: tClut, a shared colour lookup table of the software view's textures (name from the
//	SDK library's symbols, as ?mNew@tClut@@SAPAV1@PBUtGLRgbQuad@@@Z at 0x006b1c30).

#ifndef tClut_h
#define tClut_h 1

#include "unsorted/tGLPixFmt.h"
#include "unsorted/tGLRgbQuad.h"

class tClut;

// The list of every table in use (0x006b1c30 links a new one in at the front).
extern tClut *g_00c7c5ac;

class tClut
{
public:
	static tClut *mNew( const tGLRgbQuad *palette );    // 0x006b1c30, finds an equal palette or makes one
	static void mSetPixelFormat( const tGLPixFmt &format );    // 0x006b1ee0

	// HYPOTHESIS: inline, from the unlinking that ~tTexInfo (0x006b1f80) and its methods hold
	// expanded between the null test of a delete and the operator delete call.
	~tClut()
	{
		tClut *previous = 0;
		tClut *entry = g_00c7c5ac;
		while ( entry && entry != this )
		{
			previous = entry;
			entry = entry->field_0000;
		}
		if ( previous )
			previous->field_0000 = field_0000;
		else
			g_00c7c5ac = field_0000;
	}

protected:
	void mBuildRamps();    // 0x006b1d00

public:
	tClut *field_0000;    // the next in the list
	char field_0004[0x4000];    // HYPOTHESIS: the ramps mBuildRamps fills
	tGLRgbQuad field_4004[256];    // the palette
	int field_4404;    // the reference count
};

// The allocation in mNew (operator new of 0x4408 bytes) gives the size.
typedef char tClut_size_is_0x4408[ sizeof( tClut ) == 0x4408 ? 1 : -1 ];

#endif // tClut_h
