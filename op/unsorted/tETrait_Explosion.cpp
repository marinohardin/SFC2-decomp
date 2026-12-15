#include "unsorted/tETrait_Explosion.h"

extern const char *g_0085adf0;	// HYPOTHESIS: the class name string pointer

// FUNCTION: STARFLEETOP 0x00536f73
const char *tETrait_Explosion::vfunction6()
{
	return g_0085adf0;
}

// FUNCTION: STARFLEETOP 0x00536f79
// FUNCTION: STARFLEETOP 0x00536f95
tETrait_Explosion::~tETrait_Explosion()
{
	// HYPOTHESIS: the object at +0x2c is released through its slot 9
	if (field_2c) {
		typedef void (__fastcall *tSlotFn)(void *aThis, int aEdx);
		tSlotFn *vtbl = *(tSlotFn **)field_2c;
		vtbl[9](field_2c, 0);
	}
}
