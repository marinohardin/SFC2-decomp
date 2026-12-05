#include "Source/entity/entity_physical.h"

// HYPOTHESIS: only the destructor and the model pointer at 0x9c are declared. The destructor
// calls ~tEntity (0x0040ffc9), so the base is tEntity.
class tEntity_ShipPiece : public tEntity
{
public:
	virtual ~tEntity_ShipPiece();

	char field_0x88[0x14];
	// HYPOTHESIS: the same kind of object as tPhysicalEntity's at 0x88; it is disposed of the
	// same way, through slot 1.
	tObject_00413a8d_arg *field_0x9c;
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
