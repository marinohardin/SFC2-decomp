//	tEntity_Astral_Edge_O_Space.h: tEntity_Astral_Edge_O_Space, an edge of the map.
// Evidence:  class (RTTI: base tEntity_Astral, vftable 0x0079675c; original file unknown)

#ifndef tEntity_Astral_Edge_O_Space_h
#define tEntity_Astral_Edge_O_Space_h 1

#include "unsorted/tEntity_Astral.h"

// The vftable (68 slots) overrides slots 0, 3, 17 and 66 (0x00411a4b, 0x00411bda, 0x00411a3a,
// 0x00411a72) and adds slot 67 (0x00411a3e). The destructor is the implicit one: 0x00411a4b calls
// ~tEntity_Astral (0x00411a67) directly.
class tEntity_Astral_Edge_O_Space : public tEntity_Astral
{
public:
	tEntity_Astral_Edge_O_Space();
	void* scalar_deleting_destructor(unsigned char flags);
	// Slot 3: the first call for each corner keeps the entity in g_008e090c or g_008e0910 and its
	// position in g_008e08b8 or g_008e08a8; later ones draw the near edges with 0x00411cf3.
	virtual void vfunction4(tObject_00413ac3_arg *aObject);
	virtual int vfunction18();
	// Slot 66: compares the argument with what tEntityMgr's 0x00424946 returns and sets
	// field_0x1bc and field_0x1bd from its position.
	virtual void vfunction67(tEntity_Astral *aOther);
	virtual void vfunction68(char param_1);

	// HYPOTHESIS: an empty member function at 0x005d80e0, which the linker shares among many;
	// 0x00411a72 calls it when the ship is within 100 of an edge.
	void fn_005d80e0();
	// HYPOTHESIS: a member function (slot 3 calls it with this in ecx and three arguments): slot
	// 3's argument and two corners.
	void fn_00411cf3(tObject_00413ac3_arg *aObject, tPoint3 *param_2, tPoint3 *param_3);

	// A bit for each edge within 200 of the entity slot 66 is given: 1, 2, 4 and 8.
	unsigned char field_0x1bc;
	// HYPOTHESIS: 0 to 3, how near the nearest edge is.
	char field_0x1bd;
	// The value slot 67 stores; 0 for the corner g_008e090c, -1 from the constructor.
	char field_0x1be;
};

// The two corners' entities, which slot 3 stores and the constructor clears.
extern tEntity_Astral_Edge_O_Space *g_008e090c;
extern tEntity_Astral_Edge_O_Space *g_008e0910;
// The two corners' positions, which slot 3 stores and slot 66 measures from.
extern tPoint3 g_008e08a8;
extern tPoint3 g_008e08b8;

#endif	// tEntity_Astral_Edge_O_Space_h
