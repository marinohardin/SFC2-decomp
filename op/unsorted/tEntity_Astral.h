//	tEntity_Astral.h: tEntity_Astral, the base of the astral entities (suns, fissures, worm holes
//	and the others).
// Evidence:  class (RTTI: base tPhysicalEntity, vftable 0x0079609c; original file unknown)

#ifndef tEntity_Astral_h
#define tEntity_Astral_h 1

#include "Source/entity/entity_physical.h"

// The vftable has 67 slots, 0 to 66: slot 17 and the new slot 66 are _purecall (0x00737f86),
// slots 62 and 64 the default the weapons share (0x00504078), slot 65 0x0041c23c (returns 0).
// tEntityMgr keeps the astral entities in an array of their own (mAddAstralEntity).
class tEntity_Astral : public tPhysicalEntity
{
public:
	// HYPOTHESIS: the original inlines this constructor into every derived one and it does
	// the work written in the Fissure constructor (unsorted/fn_00411790.cpp); written there,
	// VC6 keeps it inline.
	tEntity_Astral() {}
	virtual ~tEntity_Astral();
	virtual int vfunction18() = 0;
	virtual float vfunction63();
	virtual float vfunction65();
	virtual short vfunction66(char aValue);
	// HYPOTHESIS: the argument (tEntity_Astral_Sun's override 0x00410d7e compares it with the
	// object and passes it on).
	virtual void vfunction67(tEntity_Astral *aOther) = 0;

	// No member of its own: at 0x1bc tEntity_Astral_Edge_O_Space has three bytes where the
	// others have a word.
};

// FUNCTION: STARFLEETOP 0x00411a67
inline tEntity_Astral::~tEntity_Astral() {}

typedef char tEntity_Astral_size_is_0x1bc[sizeof(tEntity_Astral) == 0x1bc ? 1 : -1];

#endif	// tEntity_Astral_h
