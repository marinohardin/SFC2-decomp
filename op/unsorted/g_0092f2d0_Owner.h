#ifndef UNSORTED_G_0092F2D0_OWNER_H
#define UNSORTED_G_0092F2D0_OWNER_H

#include "unsorted/tPrimitiveSphere.h"

// HYPOTHESIS: a static member (its destructor at exit is guarded); the class is not known.
class g_0092f2d0_Owner
{
public:
	static tPrimitiveSphere g_0092f2d0;	// HYPOTHESIS: the sphere every ADD blast draws
};

#endif
