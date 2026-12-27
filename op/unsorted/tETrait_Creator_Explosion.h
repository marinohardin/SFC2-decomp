//	tETrait_Creator_Explosion.h: tETrait_Creator_Explosion, which makes a tETrait_Explosion.
// Evidence:  class (RTTI: base tETrait_Creator, vftable 0x007b0600; original file unknown)

#ifndef tETrait_Creator_Explosion_h
#define tETrait_Creator_Explosion_h 1

#include "unsorted/tETrait_Creator.h"

class tETrait_Explosion;

// Laid out as tETrait_Creator_PlasmaVent. Slot 0 is the deleting destructor all these creators
// share (0x0053696a), so no destructor is declared: the original's is the compiler's own.
class tETrait_Creator_Explosion : public tETrait_Creator
{
public:
	tETrait_Creator_Explosion();	// 0x005370a7: the base's constructor, then the vftable store
	// Slot 1: allocates 0x30 bytes. Claimed as a free function in this class's unit.
	virtual tETrait_Explosion *fn_005370bf();
	// Slot 2: the trait's name, from the pointer its own slot 5 returns.
	virtual const char *fn_005370b9();
};

#endif	// tETrait_Creator_Explosion_h
