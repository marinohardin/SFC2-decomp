#include "Source/entity/entity_physical.h"

extern double g_00c7c150;	// HYPOTHESIS: the game clock
// MATCH-ONLY: the original divides 1.0 by the 30.0f at this address at run time; VC6 folds every
// literal form tried. HYPOTHESIS: a constant of the original's whose name is not known.
extern const float g_0079727c;

// HYPOTHESIS: only the members the destructor and vfunction3 use are declared. The destructor
// calls ~tEntity (0x0040ffc9), so the base is tEntity.
class tEntity_ShipPiece : public tEntity
{
public:
	virtual ~tEntity_ShipPiece();
	virtual void vfunction3();

	// HYPOTHESIS: the meanings of the times and points are read from vfunction3 only.
	double field_0x88;
	double field_0x90;
	float field_0x98;
	// HYPOTHESIS: the same kind of object as tPhysicalEntity's at 0x88; it is disposed of the
	// same way, through slot 1.
	tObject_00413a8d_arg *field_0x9c;
	char field_0xa0[0x8c];
	tPoint3 field_0x12c;
	tPoint3 field_0x138;
	char field_0x144[0xc];
	tPoint3 field_0x150;
};

// FUNCTION: STARFLEETOP 0x0041b898
// FUNCTION: STARFLEETOP 0x0041b8b4
tEntity_ShipPiece::~tEntity_ShipPiece()
{
	if (field_0x9c)
	{
		field_0x9c = field_0x9c->vfunction1();
	}
}

// FUNCTION: STARFLEETOP 0x0041ba0f
void tEntity_ShipPiece::vfunction3()
{
	double now = g_00c7c150;
	field_0x98 = (1.0 / g_0079727c) * (now - field_0x88);
	if (field_0x98 >= 1.0f)
	{
		vfunction5();
	}
	else
	{
		float elapsed = (float)(now - field_0x90);
		fn_00417d3f(fCurrPos + field_0x12c * elapsed);
		field_0x150 += field_0x138 * elapsed;
	}
	field_0x90 = now;
	tEntity::vfunction3();
}
