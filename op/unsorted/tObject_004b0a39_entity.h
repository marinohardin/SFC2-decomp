//	tObject_004b0a39_entity.h: the entity tMyHud3D draws around.
// Evidence:  none for a class name

#ifndef tObject_004b0a39_entity_h
#define tObject_004b0a39_entity_h 1

#include "Source/entity/entity_physical.h"

// HYPOTHESIS: the entity tMyHud3D draws around; a class derived from tPhysicalEntity, since
// 0x004b0a39 calls 0x00413b34 on it and slots past tPhysicalEntity's last (vfunction66).
// vfunctionN is slot N-1 of its vftable, as for tPhysicalEntity.
class tObject_004b0a39_entity: public tPhysicalEntity
{
public:
	virtual void vfunction67();
	// HYPOTHESIS: returns a truth value; with the global at 0x00918888 in state 5 it selects
	// the position from 0x0041613e.
	virtual bool vfunction68();
	// HYPOTHESIS: returns an int; 0x004b1ba9 compares it with 0x00525081 of the entity table.
	virtual int vfunction69();
	// HYPOTHESIS: returns an int; 0x004b0a39 draws only while it is below 13.
	virtual int vfunction70();
	// HYPOTHESIS: returns a one-byte value; 0x004b1ba9 compares it with 2.
	virtual char vfunction71();
	// HYPOTHESIS: returns a truth value; 0x004b1ba9 picks the second texture row when it is true.
	virtual bool vfunction72();

	// HYPOTHESIS: returns a point by value that 0x004b0a39 adds to fCurrPos.
	tPoint3 fn_004130d0();
	// HYPOTHESIS: takes an index from 0 to 5 and returns a level from which 0x004b0a39 picks
	// an entry of the table at 0x00852448 (0 to 9) and a kind (1 to 3).
	int fn_00415672(int aIndex);
	// HYPOTHESIS: returns a 2-byte value that 0x004b14db compares with field_0x90.
	short fn_0041556f();
	// HYPOTHESIS: takes a point by value; tMyHud3D::vfunction8 calls it.
	void fn_004b26ca(tPoint3 aPoint);
};

#endif	// tObject_004b0a39_entity_h
