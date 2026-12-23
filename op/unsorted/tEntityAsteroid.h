//	tEntityAsteroid.h: tEntityAsteroid, an asteroid entity.
// Evidence:  RTTI (base tPhysicalEntity), vftable 0x00795d38; original file unknown.

#ifndef tEntityAsteroid_h
#define tEntityAsteroid_h 1

#include "Source/entity/entity_physical.h"

// The vftable overrides slots 3 to 6, 10, 17 and 24, and fills the three pure slots 62, 64 and 65
// with bodies the linker folded with other classes' (0x00504078, 0x0041c23c).
class tEntityAsteroid : public tPhysicalEntity
{
public:
	tEntityAsteroid();
	// scalar deleting destructor 0x0041066f
	virtual ~tEntityAsteroid();
	// slot 3 (0x00410696): calls tPhysicalEntity's.
	virtual void vfunction4(tObject_00413ac3_arg *aObject);
	// slot 4 (0x004109cf)
	virtual void vfunction5();
	// slot 5 (0x00410711)
	virtual void vfunction6(float aValue);
	void fn_004107a4(int type);
	// slot 6 (0x0041095a)
	virtual void vfunction7(tObject_0041018e_arg *param_1, int param_2);
	// slot 10 (0x004106a2)
	virtual void vfunction11(tSFCStream &s, int32u mode);
	// slot 17 (0x004545cb)
	virtual int vfunction18();
	// slot 24 (0x004108c9)
	virtual void vfunction25(tID aID);
	// slots 62 and 64: 0x00504078, a body shared with the weapons' default (loads a constant).
	virtual float vfunction63();
	virtual float vfunction65();
	// slot 65: 0x0041c23c (xor ax, ax), folded with tEntity_Weapon::vfunction66.
	virtual short vfunction66(char aValue);

	// The stream labels at 0x004106a2 and signed loads at 0x00410711.
	short fSpinX;
	short fSpinY;
	short fSpinZ;
};

// HYPOTHESIS: 0x1c4 bytes, the RTTI class estimate.
typedef char tEntityAsteroid_size_is_0x1c4[ sizeof( tEntityAsteroid ) == 0x1c4 ? 1 : -1 ];

#endif	// tEntityAsteroid_h
