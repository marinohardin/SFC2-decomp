//	tHullSystem.h: tHullSystem, the ship's hull (a repairable ship system).
// Evidence:  RTTI (base tRepairableShipSystem), vftable 0x0079ad9c; original file unknown.

#ifndef tHullSystem_h
#define tHullSystem_h 1

#include "unsorted/tIndividualShipSystem.h"

// The vftable (99 slots) is tRepairableShipSystem's slot for slot, and the constructor
// (0x00439c49) stores nothing past the base, so the class overrides nothing and adds no
// member. Its scalar deleting destructor is the one tLabSystem shares (0x00444ce3).
class tHullSystem : public tRepairableShipSystem
{
public:
	// HYPOTHESIS: as tLabSystem's (ret 0x10): the body stores the first argument at +0x2c and
	// the second at +0x28, reads ints at +4, +8 and +0xc of the third, and the fourth is not
	// read. Its unwind path is the one that calls ~tRepairableShipSystem out of line
	// (0x00439ce8, emitted just after it).
	tHullSystem(fn_owner_type *param_1, int param_2, int *param_3, int param_4);
};

// HYPOTHESIS: no member past the base (the constructor's stores); no allocation seen.
typedef char tHullSystem_size_is_0x80[ sizeof( tHullSystem ) == 0x80 ? 1 : -1 ];

#endif	// tHullSystem_h
