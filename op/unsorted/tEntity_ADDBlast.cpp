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
	virtual int vfunction18();	// HYPOTHESIS: overrides tEntity's slot 18, which returns an int

	char field_0x88[8];
	tFx_ADDBlast *field_0x90;
	tFx_ADDBlast *field_0x94;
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
