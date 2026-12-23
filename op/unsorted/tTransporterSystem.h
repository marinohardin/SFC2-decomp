//	tTransporterSystem.h: tTransporterSystem, a ship's transporters.
// Evidence:  class (RTTI .?AVtTransporterSystem@@, vtable 0x0079e448; original file unknown)

#ifndef tTransporterSystem_h
#define tTransporterSystem_h 1

#include <vector>

#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tHexPoint.h"

class tTransporterSystem : public tRepairableShipSystem
{
public:
	virtual ~tTransporterSystem();
	// HYPOTHESIS: a non-virtual member of this class; the symbol table gives no class, and only
	// the address (between this class's functions) and the ECX use point here.
	int fn_00455dac();
	// HYPOTHESIS: also a member of this class; the symbol table gives none. Its bound matches the
	// 25 elements of m_d4, and the offset it reads is right after that array.
	int fn_00455db8(int index);
	// HYPOTHESIS: a member of this class too; the symbol table gives none. It returns an element
	// of m_d4 by index.
	tMinMaxFloat* fn_00455dcf(int index);
	bool fn_00455de9();
	// HYPOTHESIS: a member of this class too; the symbol table gives none.
	int fn_00455e46();
	// HYPOTHESIS: vftable slot 75, declared as in tCloakSystem and tShuttleBaySystem (the base
	// header still has it as void vfunction76()). The second argument is popped and never read.
	virtual float vfunction76(float amount, int param_2);
	// HYPOTHESIS: a member of this class: it lies between this class's functions, reads +0xb0 and
	// +0xc0 as tTransporterPanel's vfunction5 (0x004935d6) does before calling it, and calls
	// slot 107 of the owner at +0x2c.
	void fn_00456276();

	// HYPOTHESIS: members known mostly from the destructor; 0x80..0x93 and 0xb4..0xbf are not
	// identified.
	// HYPOTHESIS: the 0x24-byte value objects at +0xd4 are tMinMaxFloat; the destructor shows only
	// the size and the tValueBase base (the array's element destructor is the folded copy at
	// 0x004a719c).
	char pad80[0x94 - 0x80];
	// HYPOTHESIS: a tValue<float>: 0x1c bytes, so that it ends at the int at +0xb0.
	tValue<float> m_94;
	// HYPOTHESIS: a mode; tTransporterPanel's vfunction5 (0x004935d6) sets 5 or 6 and 0x00456276
	// compares it with 6.
	int field_b0;
	char padb4[0xc0 - 0xb4];
	// HYPOTHESIS: an int; the same two functions compare it with 0x80 and with 3.
	int field_c0;
	// HYPOTHESIS: the element type is the one the symbol of the vector's destructor
	// (0x0042b0af) names.
	std::vector<tHexPoint> m_c4;
	tMinMaxFloat m_d4[25];
	// HYPOTHESIS: element type; the bytes show only a 4-byte read.
	int m_458[25];
};

#endif	// tTransporterSystem_h
