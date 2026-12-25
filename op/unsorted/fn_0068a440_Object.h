//	fn_0068a440_Object.h: the text object 0x0068a440 builds.
// Evidence:  class (tDisableToggle builds it at +0x17c, tStaticText at +0xd4; original file unknown)

#ifndef fn_0068a440_Object_h
#define fn_0068a440_Object_h 1

#include "Tiger/tstring.h"

class fn_006868b0;
class tSurface;
struct tRect;

// HYPOTHESIS: the class 0x0068a440 builds, 0x3c bytes: a tString first, then words the
// constructor clears or sets. Neither the exe nor the SDK names it.
class fn_0068a440_Object
{
public:
	fn_0068a440_Object();	// 0x0068a440
	// HYPOTHESIS: draws the text on a surface; tStaticText (0x0068ad70) calls it on its +0xd4.
	void fn_0068a700( tSurface *surface, const tString &text, fn_006868b0 place, int a,
		const tRect *area );

	tString field_0;
	unsigned char field_28[ 0x38 - 0x28 ];
	short field_38;	// HYPOTHESIS: clear when the string names the notifier to follow (0x0068ac60)
	unsigned char field_3a[ 0x3c - 0x3a ];
};

#endif	// fn_0068a440_Object_h
