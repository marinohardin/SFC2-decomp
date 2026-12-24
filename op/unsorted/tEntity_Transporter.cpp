//	tEntity_Transporter.cpp: tEntity_Transporter, a transporter entity.

#include "unsorted/tEntity.h"

// tFx_Transporter is in unsorted/tFx_Transporter.h; empty lines keep the line numbers.
#include "unsorted/tFx_Transporter.h"















// tEntity_Transporter is in unsorted/tEntity_Transporter.h.
#include "unsorted/tEntity_Transporter.h"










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
