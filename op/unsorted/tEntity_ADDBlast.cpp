//	tEntity_ADDBlast.cpp: tEntity_ADDBlast, an ADD blast entity.

#include "unsorted/tEntity.h"

// HYPOTHESIS: the objects at +0x90 and +0x94 are tFx_ADDBlast (a class in the exe), declared only
// with the slots the destructor below calls; slot 10 is its release call.
class tFx_ADDBlast
{
public:
	virtual ~tFx_ADDBlast();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual void vfunction10();
};

// HYPOTHESIS: the base is tEntity, or a class between them; only the members this unit's matched
// functions need are declared.
class tEntity_ADDBlast : public tEntity
{
public:
	virtual ~tEntity_ADDBlast();
	virtual float vfunction14();
	virtual int vfunction18();	// HYPOTHESIS: overrides tEntity's slot 18, which returns an int
	virtual void vfunction23();	// HYPOTHESIS: slots 23 and 24 are placeholders that keep the vftable order
	virtual void vfunction24();
	virtual void vfunction25(int param_1);

	char field_0x88[8];
	tFx_ADDBlast *field_0x90;
	tFx_ADDBlast *field_0x94;
	float field_0x98;	// HYPOTHESIS: a scale on the radius; slot 14 returns the product
	char field_0x9c[8];
	int field_0xa4;	// HYPOTHESIS: a 4-byte value; slot 25 stores its argument here
};

// FUNCTION: STARFLEETOP 0x00420e46
int tEntity_ADDBlast::vfunction18()
{
	return 7;
}

// FUNCTION: STARFLEETOP 0x00420e4a
// FUNCTION: STARFLEETOP 0x00420e66
tEntity_ADDBlast::~tEntity_ADDBlast()
{
	if (field_0x90)
	{
		field_0x90->vfunction10();
		field_0x90 = 0;
	}
	if (field_0x94)
	{
		field_0x94->vfunction10();
		field_0x94 = 0;
	}
}

// FUNCTION: STARFLEETOP 0x00420f49
void tEntity_ADDBlast::vfunction25(int param_1)
{
	field_0xa4 = param_1;
}

// FUNCTION: STARFLEETOP 0x004210bc
float tEntity_ADDBlast::vfunction14()
{
	return field_0x98 * fRadius;
}
