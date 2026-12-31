//	g_009463a8_Owner.h: the sphere every mine blast draws, defined in unsorted/fn_004FE000.cpp.

#ifndef g_009463a8_Owner_h
#define g_009463a8_Owner_h 1

#include "unsorted/tPrimitiveSphere.h"

// HYPOTHESIS: a static data member, for its exit destructor tests a guard byte (0x009463a2); neither its
// name nor the class that declares it is known.
class g_009463a8_Owner
{
public:
	static tPrimitiveSphere g_009463a8;	// 0x009463a8
};

#endif	// g_009463a8_Owner_h
