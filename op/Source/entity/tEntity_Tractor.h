//	tEntity_Tractor.h: tEntity_Tractor, the tractor beam entity.
// Evidence:  class (RTTI: base tEntity, vftable 0x00797320; original file unknown)

#ifndef tEntity_Tractor_h
#define tEntity_Tractor_h 1

#include "unsorted/tEntity.h"
#include "unsorted/tFx_Tractor.h"

// 0xb8 bytes (RTTI's estimate; the last member read, the double at +0xb0, ends there). The
// constructor 0x0041bb65 takes the two IDs; tPhysicalEntity (entity_physical.cpp) creates it when
// a tractor beam starts. The archive slot 10 (0x0041bc2c) names fBirthTime and fScale. Slot 2
// (0x0041bc90) looks up the entities at +0xac and +0x9c, feeds the effect at +0x90 their points
// and fScale (its slots 12 and 13) and keeps the time of its last pull at +0xb0. Slot 17
// (0x0041bbbf) returns 0x10.
class tEntity_Tractor : public tEntity
{
public:
	tEntity_Tractor(tID aEntity, tID aTarget);
	virtual ~tEntity_Tractor();
	virtual void vfunction3();
	virtual void vfunction11(tSFCStream &s, int32u mode);
	virtual float vfunction14();
	virtual int vfunction18();

	double		fBirthTime;		// +0x88
	tFx_Tractor	*field_0x90;	// HYPOTHESIS: the type (slots 12 and 13 of a tFx_ effect are called)
	float		fScale;			// +0x94
	char		field_0x98[0x9c - 0x98];
	tID			field_0x9c;		// HYPOTHESIS: the target's ID (looked up with 0x004249d3)
	char		field_0xa0[0xac - 0xa0];
	tID			field_0xac;		// HYPOTHESIS: the entity's ID (looked up with 0x0042496f)
	double		field_0xb0;
};

typedef char tEntity_Tractor_size_is_0xb8[sizeof(tEntity_Tractor) == 0xb8 ? 1 : -1];

#endif	// tEntity_Tractor_h
