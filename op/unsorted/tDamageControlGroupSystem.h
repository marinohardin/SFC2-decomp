//	tDamageControlGroupSystem.h: tDamageControlGroupSystem, the group of the ship's damage
//	control stations.
// Evidence:  RTTI (base tIndividualShipSystem), vftable 0x0079a47c; original file unknown.

#ifndef tDamageControlGroupSystem_h
#define tDamageControlGroupSystem_h 1

#include "unsorted/tIndividualShipSystem.h"

// The vftable overrides slots 38 and 81.
class tDamageControlGroupSystem : public tIndividualShipSystem
{
public:
	// body at 0x00438c59: stores the vftable and calls tIndividualShipSystem's destructor;
	// scalar deleting destructor 0x00438c3d.
	virtual ~tDamageControlGroupSystem();
	// slot 38 (0x00438cd0): passes its argument to slot 38 of field_58, when there is one.
	virtual void vfunction39(float param_1);
	// slot 81 (0x00438c39, shared with the other systems that return 2).
	virtual int vfunction82();
	// HYPOTHESIS: a member of this class (it lies between its destructor and slot 38, and the symbol
	// table gives no class): grades the value of slot 10 from 0 to 10.
	int fn_00438c64();

	// HYPOTHESIS: the system the group updates (slot 38 of it takes the elapsed time); seen in
	// slot 38 only.
	tIndividualShipSystem* field_58;
};

// HYPOTHESIS: 0x60 bytes: the base's 0x58, the pointer, and the class's 8-byte alignment.
typedef char tDamageControlGroupSystem_size_is_0x60[ sizeof( tDamageControlGroupSystem ) == 0x60 ? 1 : -1 ];

#endif	// tDamageControlGroupSystem_h
