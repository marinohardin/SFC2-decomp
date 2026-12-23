//	tDamageControlGroupSystem.h: tDamageControlGroupSystem, the group of the ship's damage
//	control stations.
// Evidence:  RTTI (base tIndividualShipSystem), vftable 0x0079a47c; original file unknown.

#ifndef tDamageControlGroupSystem_h
#define tDamageControlGroupSystem_h 1

#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tDamageControlSystem.h"
#include "unsorted/tInternalRepairSystem.h"

// The vftable overrides slots 38 and 81.
class tDamageControlGroupSystem : public tIndividualShipSystem
{
public:
	// HYPOTHESIS: the parameter types, as for the other ship systems; the body (0x00438b2a) stores
	// the first at +0x2c and the second at +0x28. The third points at the ship's system entries
	// (five ints each, the type at +0xc), the fourth is their count.
	tDamageControlGroupSystem(int param_1, int param_2, int* param_3, int param_4);
	// body at 0x00438c59:stores the vftable and calls tIndividualShipSystem's destructor;
	// scalar deleting destructor 0x00438c3d.
	virtual ~tDamageControlGroupSystem();
	// slot 38 (0x00438cd0): passes its argument to slot 38 of field_58, when there is one.
	virtual void vfunction39(float param_1);
	// slot 81 (0x00438c39, shared with the other systems that return 2).
	virtual int vfunction82();
	// HYPOTHESIS: a member of this class (it lies between its destructor and slot 38, and the symbol
	// table gives no class): grades the value of slot 10 from 0 to 10.
	int fn_00438c64();

	// The systems the constructor makes for entry types 0x5e and 0x5f; slot 38 updates the first.
	tDamageControlSystem* field_58;
	tInternalRepairSystem* field_5c;
};

// 0x60 bytes: the base's 0x58 and the two pointers.
typedef char tDamageControlGroupSystem_size_is_0x60[ sizeof( tDamageControlGroupSystem ) == 0x60 ? 1 : -1 ];

#endif	// tDamageControlGroupSystem_h
