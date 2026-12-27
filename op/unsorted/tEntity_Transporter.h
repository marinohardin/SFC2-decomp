//	tEntity_Transporter.h: tEntity_Transporter, a transporter entity.
// Evidence:  class (RTTI; original file unknown)

#ifndef tEntity_Transporter_h
#define tEntity_Transporter_h 1

#include "unsorted/tEntity.h"

class tFx_Transporter;

// HYPOTHESIS: the base is tEntity, or a class between them; only the members the matched
// functions need are declared.
class tEntity_Transporter : public tEntity
{
public:
	// HYPOTHESIS: the ID of the entity that sends, and the point it sends to; from the call
	// in 0x004182dd.
	tEntity_Transporter(tID aID, tPoint3 aPoint);
	virtual ~tEntity_Transporter();
	virtual int vfunction18();
	virtual void vfunction11(tSFCStream &s, int32u mode);

	char field_0x88[8];
	tFx_Transporter *field_0x90;
	// HYPOTHESIS: not identified; 0x004182dd allocates 0xb0 bytes for the object.
	char field_0x94[0x1c];
};

#endif	// tEntity_Transporter_h
