#include "Source/entity/entity_physical.h"

// HYPOTHESIS: only the slots up to the last one called (offset 0x2c) are declared; the base the
// exe's RTTI gives, tFx_Base, is declared only inside another unit and is left out here.
class tFx_Corpses
{
public:
	virtual ~tFx_Corpses();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual void vfunction10();
	virtual void vfunction11();
	// HYPOTHESIS: two points and a float; 0x004120ea passes the entity's position twice and 1.0.
	virtual void vfunction12(const tPoint3 &aPoint1, const tPoint3 &aPoint2, float aValue);
};

// HYPOTHESIS: only the overrides at slots 2 and 17 and the member at 0x1bc are declared.
class tEntity_Corpses : public tPhysicalEntity
{
public:
	tEntity_Corpses();
	virtual ~tEntity_Corpses();
	virtual void vfunction3();
	virtual int vfunction18();

	tFx_Corpses *field_0x1bc;
};

// HYPOTHESIS: returns the effect object the entity keeps; 0x004edc1e takes no argument.
tFx_Corpses *fn_004edc1e();

void __cdecl fn_007364c0(char *aDest, const char *aSource);

// FUNCTION: STARFLEETOP 0x00411f4f
tEntity_Corpses::tEntity_Corpses()
	: field_0x1bc(fn_004edc1e())
{
	fProperties |= 3;
	fClassification |= 1;
	fn_007364c0((char *)&field_0x11c, "KDEAD");
	tPoint3 pos(0.0f, 0.0f, 0.0f);
	fn_0041089e(&pos);
}

// FUNCTION: STARFLEETOP 0x00411fcd
int tEntity_Corpses::vfunction18()
{
	return 0x15;
}

// FUNCTION: STARFLEETOP 0x00411fd1
// FUNCTION: STARFLEETOP 0x00411fed
tEntity_Corpses::~tEntity_Corpses()
{
	if (field_0x1bc)
	{
		field_0x1bc->vfunction10();
		field_0x1bc = 0;
	}
}

// FUNCTION: STARFLEETOP 0x004120ea
void tEntity_Corpses::vfunction3()
{
	tPhysicalEntity::vfunction3();
	if (field_0x1bc)
	{
		field_0x1bc->vfunction12(fCurrPos, fCurrPos, 1.0f);
	}
}
