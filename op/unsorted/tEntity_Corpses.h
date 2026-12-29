//	tEntity_Corpses.h: tEntity_Corpses, the corpses entity.
// Evidence:  class (RTTI: base tPhysicalEntity, vftable 0x00796894; original file unknown)

#ifndef tEntity_Corpses_h
#define tEntity_Corpses_h 1

#include "Source/entity/entity_physical.h"

class tFx_Corpses;

// HYPOTHESIS: only the overrides at slots 2, 4, 10 and 17, the new slot 66 and the members at 0x1bc and 0x1c0 are declared.
class tEntity_Corpses : public tPhysicalEntity
{
public:
	tEntity_Corpses();
	virtual ~tEntity_Corpses();
	virtual void vfunction3();
	virtual void vfunction5();
	virtual void vfunction11(tSFCStream &s, int32u mode);
	virtual int vfunction18();
	// Slots 62, 64 and 65 fill tPhysicalEntity's pure ones, as tEntityAsteroid's do.
	virtual float vfunction63();
	virtual float vfunction65();
	virtual short vfunction66(char aValue);
	// HYPOTHESIS: the first slot this class adds; it sets the parent's ID.
	virtual void vfunction67(long aID);

	tFx_Corpses *field_0x1bc;
	// HYPOTHESIS: the parent's ID; 0x0041203a saves it as "fParentID".
	long field_0x1c0;
};

#endif	// tEntity_Corpses_h
