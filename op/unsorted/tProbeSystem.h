//	tProbeSystem.h: tProbeSystem, the ship's probe launcher (a repairable ship system).
// Evidence:  RTTI (base tRepairableShipSystem), vftable 0x0079dca8; original file unknown.

#ifndef tProbeSystem_h
#define tProbeSystem_h 1

#include "unsorted/tIndividualShipSystem.h"

// Members from +0x80, where tRepairableShipSystem ends. The constructor (0x00449714, its
// exception frame set up before 0x0044971e) builds a tValue<long> at +0x84 and a tMinMaxFloat
// at +0xa0, which no header declares yet; their bytes are kept as padding.
class tProbeSystem : public tRepairableShipSystem
{
public:
	// HYPOTHESIS: three arguments (0x0044908a pushes them): the first is stored at +0x2c, the
	// second at +0x28, and the third points at two ints the constructor reads at +4 and +8.
	tProbeSystem(int param_1, int param_2, int param_3);
	// body at 0x00449816; scalar deleting destructor 0x004497fa.
	virtual ~tProbeSystem();
	// slot 71 (0x00439ff6)
	virtual float vfunction72();
	// slot 75 (0x0043a03d): reads m_9c, m_80 and m_b8 and calls slot 2 of the tMinMaxFloat
	// at +0xa0 with a float.
	virtual float vfunction76(float param_1, float param_2);

	// MATCH-ONLY: the first test of vfunction72 reads m_b8 through an inline accessor, which
	// loads the limit before the member; its name is not known.
	float fn_b8() { return m_b8; }

	// The constructor stores 0 here.
	int   m_80;
	// HYPOTHESIS: a tValue<long> (0x18 bytes).
	char  unk_84[0x9c - 0x84];
	// The constructor stores (field_14 >> 7) * 5 here.
	int   m_9c;
	// HYPOTHESIS: a tMinMaxFloat (0x24 bytes); m_b8 is its value, which vfunction76 reads.
	char  unk_a0[0xb8 - 0xa0];
	float m_b8;
	char  unk_bc[0xc8 - 0xbc];
};

// HYPOTHESIS: 0xc8 bytes, from a 0x24-byte tMinMaxFloat at +0xa0 (tIndividualShipSystemList
// holds them 0x24 bytes apart) and the class's 8-byte alignment.
typedef char tProbeSystem_size_is_0xc8[ sizeof( tProbeSystem ) == 0xc8 ? 1 : -1 ];

#endif	// tProbeSystem_h
