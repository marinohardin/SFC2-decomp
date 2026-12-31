//	tPrimitiveSphere.h: tPrimitiveSphere, a sphere drawn as a primitive.
// Evidence:  class (RTTI .?AVtPrimitiveSphere@@, parent tSphere, vtable 0x007a978c; original
//            file unknown)

#ifndef tPrimitiveSphere_h
#define tPrimitiveSphere_h 1

#include "unsorted/tApp3dBase.h"
#include "unsorted/tSphere.h"

// tFx_MineBlast's slot 15 (0x004fe33e) calls tSphere's vfunction8 and vfunction10 and this
// class's vfunction4 on one global object, as RTTI's base says. HYPOTHESIS: vfunction4 takes a
// tView3D here and a placeholder class in tSphere, so this declaration hides the base's slot
// where the original overrides it; only direct calls are written against it.
class tPrimitiveSphere : public tSphere
{
public:
	tPrimitiveSphere();
	virtual ~tPrimitiveSphere();	// 0x004ec26a, called by its deleting destructor (0x004ec28d)
	virtual void vfunction4(tView3D *view);
	// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
	tPrimitiveSphere* scalar_deleting_destructor( unsigned char flags );
};

#endif	// tPrimitiveSphere_h
