//	tETrait_Creator_PlasmaVent.h: tETrait_Creator_PlasmaVent (RTTI; original file unknown).

#ifndef tETrait_Creator_PlasmaVent_h
#define tETrait_Creator_PlasmaVent_h 1

#include "unsorted/tETrait_Creator.h"

class tETrait_PlasmaVent;

// RTTI: tETrait_Creator_PlasmaVent, derived from tETrait_Creator; its constructor is 0x00537b6f
// and slot 1 (0x00537b87) allocates a tETrait_PlasmaVent.
class tETrait_Creator_PlasmaVent : public tETrait_Creator
{
public:
	tETrait_Creator_PlasmaVent();
	virtual tETrait_PlasmaVent *fn_00537b87();
	// Slot 2: the trait's name.
	virtual const char *fn_00537b81();
};

#endif	// tETrait_Creator_PlasmaVent_h
