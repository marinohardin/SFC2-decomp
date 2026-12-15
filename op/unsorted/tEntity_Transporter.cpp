//	tEntity_Transporter.cpp: tEntity_Transporter, a transporter entity.

#include "unsorted/tEntity.h"

// tFx_Transporter is in unsorted/tFx_Transporter.h; empty lines keep the line numbers.
#include "unsorted/tFx_Transporter.h"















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
