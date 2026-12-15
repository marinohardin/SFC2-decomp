// Unit:      unsorted/tFx_DisruptorMuzzleFlash.cpp

#include "unsorted/tFx_DisruptorMuzzleFlash.h"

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
