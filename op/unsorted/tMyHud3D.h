//	tMyHud3D.h: tMyHud3D, the game's 3D heads-up display.
// Evidence:  class (RTTI .?AVtMyHud3D@@, parent tHud3D, vtable 0x007a1590; original file unknown)

#ifndef tMyHud3D_h
#define tMyHud3D_h 1

#include "Tiger/tvectormath.h"
#include "unsorted/tHud3D.h"

class tObject_004b0a39_entity;
class tObject_00413ac3_arg;
class tObject_004b1ed5_arg;

// tMyHud3D: vftable 0x007a1590, 28 bytes.
class tMyHud3D: public tHud3D
{
public:
	tMyHud3D();
	virtual ~tMyHud3D();
	virtual void vfunction2(tObject_004b0a39_entity *aEntity, tObject_00413ac3_arg *aView);
	virtual void vfunction3(tObject_004b0a39_entity *aEntity, tObject_00413ac3_arg *aView);
	virtual void vfunction4(tObject_004b0a39_entity *aEntity, tObject_00413ac3_arg *aView);
	virtual void vfunction5(tObject_004b0a39_entity *aEntity, tObject_004b1ed5_arg *aObject,
		tObject_00413ac3_arg *aView);
	virtual void vfunction6(tObject_004b0a39_entity *aEntity, tObject_00413ac3_arg *aView);
	// HYPOTHESIS: (flag, entity); it sets the entity's byte at 0x79 when given one.
	virtual void vfunction7(char aFlag, tObject_004b0a39_entity *aEntity);
	// HYPOTHESIS: (point, entity); it passes the point by value to 0x004b26ca on the entity.
	virtual void vfunction8(const tPoint3 &aPoint, tObject_004b0a39_entity *aEntity);
	// HYPOTHESIS: (ID, entity); it passes the point of the object with that ID to 0x004b26ca
	// on the entity.
	virtual void vfunction9(int aID, tObject_004b0a39_entity *aEntity);
	// HYPOTHESIS: sets field_0x4 (the mode vfunction2 checks) when given 0, 1 or 3.
	virtual void vfunction10(int aValue);
	// HYPOTHESIS: (two values, flag, value); it passes the three values on to an object chosen
	// by the flag and by the kind gObject_0092deb4 reports.
	virtual void vfunction11(int aA, int aB, char aFlag, int aD);

	// HYPOTHESIS: (view, two 2-byte values, size, value); 0x004b14db calls it directly.
	void fn_004b1692(tObject_00413ac3_arg *aView, short aA, short aB, float aSize, int aValue);
	// HYPOTHESIS: returns 1 or -1, the direction of the shorter turn between two angles.
	int fn_004b1654(tAngle aFrom, tAngle aTo);

	// HYPOTHESIS: an int; vfunction2 draws only while it is at least 1.
	int field_0x4;
	// HYPOTHESIS: a flag and an int the constructor sets to 0 and -1.
	char field_0x8;
	long field_0xc;
	// HYPOTHESIS: the point of the last entity vfunction6 drew a marker for (its fPoint7A).
	tPoint3 field_0x10;

	// MATCH-ONLY: the scalar deleting destructor, written out as a member.
	tMyHud3D* scalar_deleting_destructor( unsigned char flags );
};

typedef char tMyHud3D_size_is_0x1c[sizeof(tMyHud3D) == 0x1c ? 1 : -1];

#endif	// tMyHud3D_h
