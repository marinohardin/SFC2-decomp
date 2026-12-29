// Unit:      unsorted/tPrimitiveSphere_0040D58F.cpp
// Functions: 0x0040d58f to 0x0040d58f, 1 in op/UNITS.tsv

#include "unsorted/tApp3dBase.h"

#include "unsorted/tPrimitiveSphere.h"
// The class is in unsorted/tPrimitiveSphere.h; empty lines keep the line numbers.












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
