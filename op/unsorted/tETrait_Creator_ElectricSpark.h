//	tETrait_Creator_ElectricSpark.h: tETrait_Creator_ElectricSpark, which makes a tETrait_ElectricSpark.
// Evidence:  class (RTTI: base tETrait_Creator, vftable 0x007b05c0; original file unknown)

#ifndef tETrait_Creator_ElectricSpark_h
#define tETrait_Creator_ElectricSpark_h 1

#include "unsorted/tETrait_Creator.h"

class tETrait_ElectricSpark;

// Laid out as tETrait_Creator_PlasmaVent. Slot 0 is the deleting destructor all these creators
// share (0x0053696a), so no destructor is declared: the original's is the compiler's own.
class tETrait_Creator_ElectricSpark : public tETrait_Creator
{
public:
	tETrait_Creator_ElectricSpark();	// 0x00536eae: the base's constructor, then the vftable store
	// Slot 1: allocates 0x58 bytes and constructs the trait (0x005369be).
	virtual tETrait_ElectricSpark *fn_00536ec6();
	// Slot 2: the trait's name, from the pointer its own slot 5 returns.
	virtual const char *fn_00536ec0();
};

#endif	// tETrait_Creator_ElectricSpark_h
