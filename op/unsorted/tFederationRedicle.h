// unsorted/tFederationRedicle.h

#if !defined( tFederationRedicle_h )
#define tFederationRedicle_h

#include "Tiger/tvectormath.h"
#include "unsorted/fn_004966e7_object.h"
#include "unsorted/fn_0049674e_object.h"
// MATCH-ONLY: the layout of the base as this class needs it (see tTargetRedicle.h).
#define tTargetRedicle_FEDERATION
#include "unsorted/tTargetRedicle.h"

class tEntity;
class tView3D;

// HYPOTHESIS: the members are read from 0x004968b2 and 0x00496b97 only. field_04 and field_08
// are the base's.
class tFederationRedicle : public tTargetRedicle
{
public:
	tFederationRedicle();	// 0x0049668c
	virtual void fn_00496b97(tEntity *entity, tView3D *view, int value);
	virtual void fn_004968b2(tView3D *view, int bar, int part, float from, float to);

	fn_004966e7_object	field_0c[12];	// where each part of a bar is split
	fn_0049674e_object	field_9c[2];	// the moving marker of each side
	tPoint3	field_bc;	// the position on the screen
};

#endif // !defined( tFederationRedicle_h )
