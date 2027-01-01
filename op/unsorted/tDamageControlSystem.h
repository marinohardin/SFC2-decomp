//	tDamageControlSystem.h: tDamageControlSystem, a damage control station (a repairable ship
//	system).
// Evidence:  RTTI (base tRepairableShipSystem), vftable 0x0079a15c; original file unknown.

#ifndef tDamageControlSystem_h
#define tDamageControlSystem_h 1

#include "unsorted/tIndividualShipSystem.h"

// The vftable overrides slots 38, 73 and 81. Its scalar deleting destructor (0x00444ce3) is
// shared with tBridgeSystem and tLabSystem, so the class's own destructor is the implicit one.
class tDamageControlSystem : public tRepairableShipSystem
{
public:
	// HYPOTHESIS: as tBridgeSystem's; the body (0x004389ec) stores the first argument at +0x2c
	// and the second at +0x28, and reads two ints at +4 and +8 of the third.
	tDamageControlSystem(int param_1, int param_2, int* param_3, int param_4);
	// slot 38 (0x00438de6)
	virtual void vfunction39(float param_1);
	// slot 73 (0x004390fa): calls slot 72 with 1.0 and its second argument when that is
	// positive, and returns its first.
	virtual float vfunction74(float param_1, float param_2);
	// slot 81 (0x00438c39, shared with the other systems that return 2).
	virtual int vfunction82();
	// HYPOTHESIS: a member of this class (it lies directly before slot 38, takes one float too and
	// reads the ship's systems at +0x2c); repairs the ship's six shields.
	void fn_00438cea(float param_1);
	// HYPOTHESIS: a member of this class (it lies between its slots 38 and 73, and 0x0048b92a calls
	// it on what slot 70 of the ship's systems returns); a yes/no question.
	bool fn_00438f74();
	// HYPOTHESIS: likewise a member; 0x004a3eec calls it on what the same slot returns and shows
	// the float it gives in the player's shadow.
	float fn_00438f3f();
	// HYPOTHESIS: likewise a member; 0x0048b7c5 calls it on what the same slot returns, once the
	// engineering officer has taken a repair off its count.
	void fn_00438f62();
	// HYPOTHESIS: likewise a member; slot 38 calls it on itself. Picks one of five of the ship's
	// systems at random, weighted by what slot 85 returns for each, and calls slot 90 on it.
	void fn_0043901c();

	// HYPOTHESIS: the types; the constructor clears two bytes and stores a float zero at +0x84.
	bool field_80;
	bool field_81;
	float field_84;
};

// HYPOTHESIS: 0x88 bytes, from the members the constructor clears.
typedef char tDamageControlSystem_size_is_0x88[ sizeof( tDamageControlSystem ) == 0x88 ? 1 : -1 ];

#endif	// tDamageControlSystem_h
