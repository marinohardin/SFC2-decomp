#include "Source/entity/entity_physical.h"

// HYPOTHESIS: only the member at 0x1c8 and this function are declared; the base the exe's RTTI
// gives for tEntity_Mine is assumed to be tPhysicalEntity.
class tEntity_Mine : public tPhysicalEntity
{
public:
	virtual void fn_00412981(int aValue);

	char field_0x1bc[0xc];
	int field_0x1c8;
};

// FUNCTION: STARFLEETOP 0x00412981
void tEntity_Mine::fn_00412981(int aValue)
{
	field_0x1c8 = aValue;
}
