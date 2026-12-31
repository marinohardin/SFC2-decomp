//	tCommandHelmPatrol.h: tCommandHelmPatrol, a command derived from tShipCommand.
// Evidence:  class (RTTI; original file unknown)

#ifndef tCommandHelmPatrol_h
#define tCommandHelmPatrol_h 1

#include "unsorted/tShipCommand.h"
#include "Tiger/tvectormath.h"

class tCommandHelmPatrol : public tShipCommand
{
public:
	// The copy constructor (0x00524613, called out of line by the clone) is the compiler's own:
	// the original sets this class's vtable after the points are copied.
	tCommandHelmPatrol(int param_1, float param_2, unsigned char param_3, const tPoint3 *param_4);
	virtual int vfunction1();               // 0x005245d9, clones the command

	float field_10;                         // +0x10, the second constructor argument
	unsigned char field_14;                 // +0x14, the number of points, at most 10
	tPoint3 field_15[10];                   // +0x15. HYPOTHESIS: the patrol's points (12 bytes each)
};

#endif	// tCommandHelmPatrol_h
