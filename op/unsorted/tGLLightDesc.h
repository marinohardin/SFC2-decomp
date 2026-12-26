//	tGLLightDesc.h: tGLLightDesc, the description of a light (name from the SDK's symbols of
//	tView3DExt::mSetLightDescription and mGetLightDescription).

#ifndef tGLLightDesc_h
#define tGLLightDesc_h 1

#include "Tiger/tvectormath.h"

// 0x40 bytes. No member is named in the exe, so the fields carry their offsets.
// HYPOTHESIS: the types, from the copy in 0x006a9ab0 and the uses in 0x004ba357. The constructor
// is 0x006a9ea0, which does nothing; tView3DExt's constructor calls it for each of its 0x40 lights.
class tGLLightDesc
{
public:
#ifndef TGLLIGHTDESC_NO_CONSTRUCTOR	// MATCH-ONLY: set by a unit whose original has no call to it
	tGLLightDesc();
#endif

	// MATCH-ONLY: tView3DExt::mCalcLightColor (0x006a9790) reads a light as bytes.
	operator const char *() const { return (const char *)this; }

	int field_00;		// the type: 0 has a direction and no position
	tPoint3 field_04;	// the direction
	tPoint3 field_10;	// the position
	tPoint3 field_1c;	// the colour
	float field_28;		// the range
	int field_2c[5];
};

typedef char tGLLightDesc_size_is_0x40[ sizeof( tGLLightDesc ) == 0x40 ? 1 : -1 ];

#endif // tGLLightDesc_h
