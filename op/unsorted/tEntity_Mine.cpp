#include "Source/entity/entity_physical.h"

// HYPOTHESIS: only the override at slot 17, the member at 0x1c8 and its two accessors are declared;
// the base the exe's RTTI gives for tEntity_Mine is assumed to be tPhysicalEntity.
class tEntity_Mine : public tPhysicalEntity
{
public:
	virtual int vfunction18();
	virtual void fn_00412981(int aValue);
	virtual int fn_0041298e();

	char field_0x1bc[0xc];
	int field_0x1c8;
};

// FUNCTION: STARFLEETOP 0x00412981
void tEntity_Mine::fn_00412981(int aValue)
{
	field_0x1c8 = aValue;
}

// FUNCTION: STARFLEETOP 0x0041298e
int tEntity_Mine::fn_0041298e()
{
	return field_0x1c8;
}

// FUNCTION: STARFLEETOP 0x00412995
int tEntity_Mine::vfunction18()
{
	return 0x14;
}
