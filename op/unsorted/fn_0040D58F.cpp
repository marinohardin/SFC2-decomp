// Unit:      unsorted/fn_0040D58F.cpp
// Functions: 0x0040d58f to 0x0040d58f, 1 in op/UNITS.tsv

#include "unsorted/tApp3dBase.h"

// HYPOTHESIS: only the members and the virtual this unit uses; names and types follow from the
// tView3D calls that take them. The earlier virtual slots are not declared.
class tPrimitiveSphere
{
public:
	virtual void vfunction4(tView3D *view);

	tPoint3		*field_0x04;    // vertices, count in field_0x08
	int			field_0x08;
	int			field_0x0c;
	void		**field_0x10;
	int			field_0x14;     // passed by address to the view's vfunction80
};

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
