#ifndef fn_0068a440_Object_h
#define fn_0068a440_Object_h 1

#include "Tiger/tstring.h"

class tStream;

// HYPOTHESIS: the class 0x0068a440 builds, 0x3c bytes: a tString first, then words the
// constructor clears or sets. Neither the exe nor the SDK names it.
class fn_0068a440_Object
{
public:
	fn_0068a440_Object();	// 0x0068a440
	// HYPOTHESIS: the stream writer and reader; the callers do not use what they return.
	tStream& fn_0068a4e0( tStream& s );
	tStream& fn_0068a600( tStream& s );

	tString field_0;
	unsigned char field_28[ 0x3c - 0x28 ];
};

#endif	// fn_0068a440_Object_h
