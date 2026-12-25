//	tGLLightDesc.h: tGLLightDesc, the description of a light (name from the SDK's symbols of
//	tView3DExt::mSetLightDescription and mGetLightDescription).

#ifndef tGLLightDesc_h
#define tGLLightDesc_h 1

// 0x40 bytes: +0x00 the type, +0x04 the direction, +0x10 the position, +0x1c the colour, +0x28
// the range (tView3DExt's uses). HYPOTHESIS: the constructor is 0x006a9ea0, which does nothing;
// tView3DExt's constructor calls it for each of its 0x40 lights.
class tGLLightDesc
{
public:
	tGLLightDesc();

	// MATCH-ONLY: tView3DExt::mCalcLightColor (0x006a9790) reads a light as bytes.
	operator const char *() const { return field_0x00; }

	char field_0x00[0x40];
};

typedef char tGLLightDesc_size_is_0x40[ sizeof( tGLLightDesc ) == 0x40 ? 1 : -1 ];

#endif // tGLLightDesc_h
