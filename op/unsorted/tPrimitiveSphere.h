//	tPrimitiveSphere.h: tPrimitiveSphere, a sphere drawn as a primitive.
// Evidence:  class (RTTI .?AVtPrimitiveSphere@@, parent tSphere, vtable 0x007a978c; original
//            file unknown)

#ifndef tPrimitiveSphere_h
#define tPrimitiveSphere_h 1

#include "unsorted/tApp3dBase.h"

// HYPOTHESIS: only the members and the virtual 0x0040d58f uses; names and types follow from the
// tView3D calls that take them. The earlier virtual slots are not declared. RTTI gives tSphere
// as the base, whose members at +0x4..+0x14 are the ones declared here under other types; the
// base is not declared until the two agree. No size check: the declared layout stops at +0x18.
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

#endif	// tPrimitiveSphere_h
