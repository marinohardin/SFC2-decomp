//	tEntity_Astral_Pulsar.h: tEntity_Astral_Pulsar, an astral entity.
// Evidence:  class (RTTI: base tEntity_Astral, vftable 0x00796648; original file unknown)

#ifndef tEntity_Astral_Pulsar_h
#define tEntity_Astral_Pulsar_h 1

#include "unsorted/tEntity_Astral.h"
#include "unsorted/tFx_Pulsar.h"

class tEntity_Astral_Pulsar : public tEntity_Astral
{
public:
	tEntity_Astral_Pulsar();
	virtual ~tEntity_Astral_Pulsar();
	virtual int vfunction18();	// HYPOTHESIS: overrides tEntity's slot 18, which returns an int
	virtual void vfunction67(tEntity_Astral *aOther);
	// Slot 67: 0x00411790, folded with tPhysicalEntity::vfunction41; copies the name to +0x11c.
	virtual void vfunction68(const char *aName);

	// HYPOTHESIS: the effect, as tEntity_Astral_Organian's member at 0x1bc.
	tFx_Pulsar *field_0x1bc;
};

#endif	// tEntity_Astral_Pulsar_h
