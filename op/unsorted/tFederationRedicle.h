// unsorted/tFederationRedicle.h

#if !defined( tFederationRedicle_h )
#define tFederationRedicle_h

#include "Tiger/tvectormath.h"
#include "unsorted/fn_004966e7_object.h"
#include "unsorted/fn_0049674e_object.h"

class tEntity;
class tView3D;

// HYPOTHESIS: the members are read from 0x004968b2 and 0x00496b97 only. RTTI's base,
// tTargetRedicle, is left out: its header puts the position at +0x0c, where this class has the
// phases of the bars.
class tFederationRedicle
{
public:
	tFederationRedicle();	// 0x0049668c
	virtual void fn_00496b97(tEntity *entity, tView3D *view, int value);
	virtual void fn_004968b2(tView3D *view, int bar, int part, float from, float to);

	float	field_04;	// the largest radius on the screen
	int	field_08;	// the ID of the entity last marked
	fn_004966e7_object	field_0c[12];	// where each part of a bar is split
	fn_0049674e_object	field_9c[2];	// the moving marker of each side
	tPoint3	field_bc;	// the position on the screen
};

#endif // !defined( tFederationRedicle_h )
