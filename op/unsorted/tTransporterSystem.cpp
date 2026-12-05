// Unit:      unsorted/tTransporterSystem.cpp
// Evidence:  class (RTTI .?AVtTransporterSystem@@, vtable 0x0079e448; original file unknown)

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

	// HYPOTHESIS: members known only from the destructor; 0x80..0x93 and 0xb8..0xc3 are not
	// identified.
	// HYPOTHESIS: the 0x24-byte value objects at +0x94 and +0xd4 are tMinMaxFloat; the destructor
	// shows only the size and the tValueBase base (the array's element destructor is the folded
	// copy at 0x004a719c).
	char pad80[0x94 - 0x80];
	tMinMaxFloat m_94;
	char padb8[0xc4 - 0xb8];
	// HYPOTHESIS: the element type is the one the symbol of the vector's destructor
	// (0x0042b0af) names.
	std::vector<tHexPoint> m_c4;
	tMinMaxFloat m_d4[25];
	// HYPOTHESIS: element type; the bytes show only a 4-byte read.
	int m_458[25];
};

// FUNCTION: STARFLEETOP 0x00455cfe
// FUNCTION: STARFLEETOP 0x00455d1a
tTransporterSystem::~tTransporterSystem()
{
	m_c4.clear();
}

// FUNCTION: STARFLEETOP 0x00455dac
int tTransporterSystem::fn_00455dac()
{
	return field_14 >> 7;
}

// FUNCTION: STARFLEETOP 0x00455db8
int tTransporterSystem::fn_00455db8(int index)
{
	if (index < 25)
		return m_458[index];
	return 0;
}

// FUNCTION: STARFLEETOP 0x00455dcf
tMinMaxFloat* tTransporterSystem::fn_00455dcf(int index)
{
	if (index < 25)
		return &m_d4[index];
	return 0;
}

// FUNCTION: STARFLEETOP 0x00455de9
bool tTransporterSystem::fn_00455de9()
{
	int i = 0;
	if (field_2c->vfunction44() != true) {
		for (; i < fn_00455dac(); i++) {
			if (m_d4[i] == 1.0f && m_458[i] == 1)
				return true;
		}
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x00455e46
int tTransporterSystem::fn_00455e46()
{
	int count = 0;
	for (int i = 0; i < fn_00455dac(); i++) {
		if (m_d4[i] == 1.0f && m_458[i] == 1)
			count++;
	}
	return count;
}

// FUNCTION: STARFLEETOP 0x00455fbf
float tTransporterSystem::vfunction76(float amount, int param_2)
{
	if (field_45) {
		float level = vfunction72();
		if (amount < level) {
			for (int i = 0; i < 25; i++) {
				tMinMaxFloat* value = &m_d4[i];
				value->vfunction3(0.0f);
			}
			return amount;
		} else {
			return amount - level;
		}
	}
	return amount;
}
