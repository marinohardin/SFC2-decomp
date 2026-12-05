//	tEntity_Transporter.cpp: tEntity_Transporter, a transporter entity.

#include "unsorted/tEntity.h"

// HYPOTHESIS: tFx_Transporter (vtable class in the exe) is declared only with the slots the
// destructor below calls; slot 10 is its release call.
class tFx_Transporter
{
public:
	virtual ~tFx_Transporter();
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
class tEntity_Transporter : public tEntity
{
public:
	virtual ~tEntity_Transporter();
	virtual int vfunction18();

	char field_0x88[8];
	tFx_Transporter *field_0x90;
};

// FUNCTION: STARFLEETOP 0x0041bf64
int tEntity_Transporter::vfunction18()
{
	return 15;
}

// FUNCTION: STARFLEETOP 0x0041bf68
// FUNCTION: STARFLEETOP 0x0041c008
tEntity_Transporter::~tEntity_Transporter()
{
	if (field_0x90)
	{
		field_0x90->vfunction10();
		field_0x90 = 0;
	}
}
