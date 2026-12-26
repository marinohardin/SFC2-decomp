//	tETrait_Creator_Explosion_Debris.h: tETrait_Creator_Explosion_Debris, which makes a tETrait_Explosion_Debris.
// Evidence:  class (RTTI: base tETrait_Creator, vftable 0x007b0640; original file unknown)

#ifndef tETrait_Creator_Explosion_Debris_h
#define tETrait_Creator_Explosion_Debris_h 1

#include "unsorted/tETrait_Creator.h"

class tETrait_Explosion_Debris;

// Laid out as tETrait_Creator_PlasmaVent. Slot 0 is the deleting destructor all these creators
// share (0x0053696a), so no destructor is declared: the original's is the compiler's own.
class tETrait_Creator_Explosion_Debris : public tETrait_Creator
{
public:
	tETrait_Creator_Explosion_Debris();	// 0x005372d9: the base's constructor, then the vftable store
	// Slot 1: allocates 0x30 bytes. Claimed as a free function in this class's unit.
	virtual tETrait_Explosion_Debris *fn_005372f1();
	// Slot 2: the trait's name, from the pointer its own slot 5 returns.
	virtual const char *fn_005372eb();
};

#endif	// tETrait_Creator_Explosion_Debris_h
