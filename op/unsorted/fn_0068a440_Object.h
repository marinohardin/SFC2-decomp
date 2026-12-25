#ifndef fn_0068a440_Object_h
#define fn_0068a440_Object_h 1

#include "Tiger/tstring.h"

class tStream;

// HYPOTHESIS: three words that 0x00686220 copies as one member; the constructor sets the first to
// 0x80000000 and clears the others.
struct fn_0068a440_Object_Field2C
{
	int field_0;
	int field_4;
	int field_8;
};

// HYPOTHESIS: the class 0x0068a440 builds, 0x3c bytes: a tString first, then words the
// constructor clears or sets. Neither the exe nor the SDK names it.
class fn_0068a440_Object
{
public:
	fn_0068a440_Object();	// 0x0068a440
	// HYPOTHESIS: the stream writer and reader; the callers do not use what they return.
	tStream& fn_0068a4e0( tStream& s );
	tStream& fn_0068a600( tStream& s );

	// HYPOTHESIS: the argument's type; 0x00686220 calls it twice on its copy, with a global each time.
	void fn_0068a3d0( int a );
#ifdef fn_0068a440_Object_draw	// seen by tTextButton's unit alone
	// HYPOTHESIS: draws a text with this object's font and colours: tTextButton::vfunction8
	// (0x006867f0) passes itself, its text, its rectangle and the area.
	void fn_0068a7f0( class tObjBase *object, const tString &text, struct tRect rect, const struct tRect *area );
#endif

	tString field_0;
	int field_28;
	fn_0068a440_Object_Field2C field_2c;
	short field_38;
};

#endif	// fn_0068a440_Object_h
