//	tEntity_Astral_Edge_O_Space.cpp: tEntity_Astral_Edge_O_Space, an astral entity.

#include "Source/entity/entity_physical.h"

// HYPOTHESIS: two 4-byte globals the constructor clears; their types and meaning are not known.
extern int g_008e090c;
extern int g_008e0910;

// HYPOTHESIS: the base is tPhysicalEntity: the constructor stores single bytes at 0x1bd and 0x1be,
// where tEntity_Astral, as declared in unsorted/fn_00411790.cpp, has an int at 0x1bc.
class tEntity_Astral_Edge_O_Space : public tPhysicalEntity
{
public:
	tEntity_Astral_Edge_O_Space();
	virtual int vfunction18();	// HYPOTHESIS: overrides tEntity's slot 18, which returns an int

	char field_0x1bc;
	char field_0x1bd;
	char field_0x1be;

	// HYPOTHESIS: vfunction67 only holds the slot after tPhysicalEntity's last one, and may belong
	// to an intermediate base; its signature is not known. vfunction68 stores the byte at 0x1be.
	virtual void vfunction67();
	virtual void vfunction68(char param_1);
};

// FUNCTION: STARFLEETOP 0x00411a0b
tEntity_Astral_Edge_O_Space::tEntity_Astral_Edge_O_Space()
{
	g_008e090c = 0;
	g_008e0910 = 0;
	field_0x1be = -1;
	fProperties |= 5;
	field_0x1bd = 0;
}

// FUNCTION: STARFLEETOP 0x00411a3a
int tEntity_Astral_Edge_O_Space::vfunction18()
{
	return 0x19;
}

// FUNCTION: STARFLEETOP 0x00411a3e
void tEntity_Astral_Edge_O_Space::vfunction68(char param_1)
{
	field_0x1be = param_1;
}
