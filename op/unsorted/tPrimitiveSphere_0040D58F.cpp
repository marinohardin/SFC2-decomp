// Unit:      unsorted/tPrimitiveSphere_0040D58F.cpp
// Functions: 0x0040d58f to 0x0040d58f, 1 in op/UNITS.tsv

#include "unsorted/tApp3dBase.h"

#include "unsorted/tPrimitiveSphere.h"
// The class is in unsorted/tPrimitiveSphere.h; empty lines keep the line numbers.












extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x0040d56c
void fn_0040d56c()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global matrix at 0x008cc590; its name is not known.
// FUNCTION: STARFLEETOP 0x0040d57d
tMatrix g_008cc590;

// FUNCTION: STARFLEETOP 0x0040d58f
void tPrimitiveSphere::vfunction4(tView3D *view)
{
	if (field_0x04 && view)
	{
		view->mSubmitVertices(field_0x08, field_0x04);
		view->vfunction80(&field_0x14);
		view->vfunction81(field_0x0c, field_0x10, true);
	}
}
