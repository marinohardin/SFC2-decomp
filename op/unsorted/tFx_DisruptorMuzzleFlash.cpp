// Unit:      unsorted/tFx_DisruptorMuzzleFlash.cpp

#include "unsorted/tFx_DisruptorMuzzleFlash.h"
#include "unsorted/fn_008cc620_object.h"

extern float g_0092f61c;
extern float g_007a9928;	// HYPOTHESIS: the type (copied to the base's float; 1.5)
extern long g_0092f7bc;
extern bool g_0092f8d1;

// FUNCTION: STARFLEETOP 0x004ee98c
tFx_DisruptorMuzzleFlash::tFx_DisruptorMuzzleFlash(tBmpSurf *bmp)
{
	field_34 = g_0092f61c;
	field_30 = bmp;
	field_0e = 0;
	field_10 = g_007a9928;
	if (!g_0092f8d1)
	{
		g_0092f7bc = g_008cc620->vfunction2( "assets/textures/disruptor-burst.bmp", 1, 0, 0 );
		g_0092f8d1 = 1;
	}
}

// FUNCTION: STARFLEETOP 0x004eea01
void tFx_DisruptorMuzzleFlash::vfunction11()
{
	field_38 = false;
}

// The destructor has no statements of its own: 0x004eea22 only stores the vftable and goes on
// to tFx_Base's destructor.
// FUNCTION: STARFLEETOP 0x004eea06
// FUNCTION: STARFLEETOP 0x004eea22
tFx_DisruptorMuzzleFlash::~tFx_DisruptorMuzzleFlash()
{
}

// FUNCTION: STARFLEETOP 0x004fd8e3
bool tFx_DisruptorMuzzleFlash::vfunction9()
{
	return field_38;
}
