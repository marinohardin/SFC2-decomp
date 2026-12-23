//	tBridgeSystem.h: tBridgeSystem, the ship's bridge (a repairable ship system).
// Evidence:  RTTI (base tRepairableShipSystem), vftable 0x00799740; original file unknown.

#ifndef tBridgeSystem_h
#define tBridgeSystem_h 1

#include "unsorted/tIndividualShipSystem.h"

// The vftable overrides slots 22 and 81 only. Its scalar deleting destructor (0x00444ce3) is
// shared with tLabSystem and tDamageControlSystem and calls tRepairableShipSystem's destructor,
// so the class's own destructor is the implicit one.
class tBridgeSystem : public tRepairableShipSystem
{
public:
	// HYPOTHESIS: as tCloakSystem's; the body (0x00436aee, its exception frame set up before
	// 0x00436af8) stores the first argument at +0x2c and the second at +0x28, and reads two ints
	// at +4 and +8 of the third.
	tBridgeSystem(int param_1, int param_2, int* param_3, int param_4);
	// slot 22 (0x00436b97): streams field_80 after slot 23 when the flags ask for it.
	virtual unsigned mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode);
	// slot 81 (0x00438c39, shared with the other systems that return 2).
	virtual int vfunction82();

	// HYPOTHESIS: a flag; the constructor clears its byte and slot 22 streams it under the
	// name "fIsLosttoAttacker".
	bool field_80;
};

// HYPOTHESIS: 0x88 bytes: the base's 0x80, the flag, and the class's 8-byte alignment.
typedef char tBridgeSystem_size_is_0x88[ sizeof( tBridgeSystem ) == 0x88 ? 1 : -1 ];

#endif	// tBridgeSystem_h
