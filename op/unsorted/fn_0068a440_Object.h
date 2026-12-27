//	fn_0068a440_Object.h: the text object 0x0068a440 builds.
// Evidence:  class (tDisableToggle builds it at +0x17c, tStaticText at +0xd4; original file unknown)

#ifndef fn_0068a440_Object_h
#define fn_0068a440_Object_h 1

#include "Tiger/tstring.h"

class fn_006868b0;
class tObjBase;
class tStream;
class tSurface;
class tVisObject;
struct tRect;

// HYPOTHESIS: the class 0x0068a440 builds, 0x3c bytes: a tString first, then words the
// constructor clears or sets. Neither the exe nor the SDK names it.
class fn_0068a440_Object
{
public:
	fn_0068a440_Object();	// 0x0068a440
#ifndef fn_0068a440_Object_expands_copy	// MATCH-ONLY: 0x00686220 expands the compiler's own copy
	// HYPOTHESIS: a copy; tTextEdit (0x00697230) builds a temporary from its asset's +0xdc with it.
	fn_0068a440_Object( const fn_0068a440_Object &other );	// 0x0068a470
#endif
	// HYPOTHESIS: the argument's type; tTextEdit (0x00697230) passes two global words.
	void fn_0068a3d0( int a );
	// HYPOTHESIS: the stream writer and reader, by their use in tTextEditAsset's slots 5 and 6
	// (0x00698300, 0x006983d0). The reader leaves nothing in eax to return.
	tStream& fn_0068a4e0( tStream& s );
	void fn_0068a600( tStream& s );
	// HYPOTHESIS: draws the text on a surface; tStaticText (0x0068ad70) calls it on its +0xd4.
	void fn_0068a700( tSurface *surface, const tString &text, fn_006868b0 place, int a,
		const tRect *area );
	// HYPOTHESIS: the types; tTextEdit (0x00697fd0) calls it on its +0x114 with itself first.
	void fn_0068a7f0( tVisObject *object, const tString &text, fn_006868b0 place,
		const tRect *area );
#ifdef fn_0068a440_Object_draw	// seen by tTextButton's unit alone
	// MATCH-ONLY: the same function, with the place as a rectangle: tTextButton::vfunction8
	// (0x006867f0) copies its own in place, where the callers above build it with 0x006868b0.
	void fn_0068a7f0( tObjBase *object, const tString &text, tRect rect, const tRect *area );
#endif

	tString field_0;
#ifndef fn_0068a440_Object_expands_copy
	// HYPOTHESIS: four words, their meaning unknown; tTextEdit's slot 37 (0x00697230) copies them
	// as an array: with four members of their own VC6 orders the copy differently.
	int field_28[ 4 ];
#else
	// MATCH-ONLY: 0x00686220 copies the last three as one member.
	int field_28;
	struct { int field_0, field_4, field_8; } field_2c;
#endif
	short field_38;	// HYPOTHESIS: clear when the string names the notifier to follow (0x0068ac60)
};

typedef char fn_0068a440_Object_size_is_0x3c[ sizeof( fn_0068a440_Object ) == 0x3c ? 1 : -1 ];

#endif	// fn_0068a440_Object_h
