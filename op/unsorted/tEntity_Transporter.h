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
	// HYPOTHESIS: 0x0041beee pops two words, so it takes two IDs; the names are not known.
	tEntity_Transporter(tID aID, tID aOtherID);
	virtual ~tEntity_Transporter();
	virtual void vfunction3();
	virtual int vfunction18();
	virtual void vfunction11(tSFCStream &s, int32u mode);

	// The archive (0x0041c055) names the two values fBirthTime and fScale; the functions written
	// before they were typed reach them by offset.
	union
	{
		char field_0x88[8];
		double fBirthTime;
	};
	tFx_Transporter *field_0x90;
	// HYPOTHESIS: the members from here are read from 0x0041beee's stores; 0x004182dd allocates
	// 0xb0 bytes for the object.
	union
	{
		char field_0x94[4];
		float fScale;
	};
	bool field_0x98;
	tID field_0x9c;
	tPoint3 field_0xa0;	// HYPOTHESIS: the point the first constructor is given
	tID field_0xac;
};

#endif	// tEntity_Transporter_h
