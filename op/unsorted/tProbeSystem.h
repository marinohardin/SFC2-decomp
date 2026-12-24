//	tProbeSystem.h: tProbeSystem, the ship's probe launcher (a repairable ship system).
// Evidence:  RTTI (base tRepairableShipSystem), vftable 0x0079dca8; original file unknown.

#ifndef tProbeSystem_h
#define tProbeSystem_h 1

#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tBatterySystem.h"

// Members from +0x80, where tRepairableShipSystem ends. The constructor (0x00449714, its
// exception frame set up before 0x0044971e) builds a tValue<long> at +0x84 and a tMinMaxFloat
// at +0xa0.
class tProbeSystem : public tRepairableShipSystem
{
public:
	// HYPOTHESIS: four parameters (ret 0x10), as tBatterySystem's: the first is stored at +0x2c,
	// the second at +0x28, the third points at two ints read at +4 and +8; the fourth is unused.
	tProbeSystem(int param_1, int param_2, fn_004364b6_param3 *param_3, int param_4);
	// body at 0x00449816; scalar deleting destructor 0x004497fa.
	virtual ~tProbeSystem();
	// slot 71 (0x00439ff6)
	virtual float vfunction72();
	// slot 75 (0x0043a03d): reads the two values, m_80, and calls slot 2 of m_a0 with a float.
	virtual float vfunction76(float param_1, float param_2);

	// HYPOTHESIS: launch a probe with a tNetMsg_kCreateSeeker (kind 0x12) and return whether one was
	// launched: the first at no target, the second at the ship's target.
	// Launches the one the launcher is set to, when it has any left.
	bool fn_00439e98();
	bool fn_00439ed0();
	bool fn_0043a0db();

	// MATCH-ONLY: the first test of vfunction72 and both tests of vfunction76 read m_b8 through
	// an inline accessor, which changes where the compare is scheduled; its name is not known.
	float fn_b8() { return m_a0.m18; }

	// The constructor stores 0 here.
	int   m_80;
	// The constructor stores (field_14 >> 7) * 5 in its value (+0x9c).
	tValue<long> m_84;
	// slot 75 reads its value (+0xb8) and calls its slot 2.
	tMinMaxFloat m_a0;
};

// 0xc8 bytes: the 0x24-byte tMinMaxFloat ends at +0xc4, rounded up to the class's 8-byte
// alignment.
typedef char tProbeSystem_size_is_0xc8[ sizeof( tProbeSystem ) == 0xc8 ? 1 : -1 ];

#endif	// tProbeSystem_h
