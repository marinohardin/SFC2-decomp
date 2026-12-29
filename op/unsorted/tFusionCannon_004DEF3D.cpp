#include "unsorted/tFusionCannon.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/fn_004e20f4_field2c_type.h"
#include "unsorted/fn_004e2b02_ship_type.h"
#include "unsorted/tObject_0092deb4.h"

extern tEntityMgr g_008e1060;
extern double g_0079a148;

// HYPOTHESIS: a flag under which each shot is reported through 0x004d8916, as in tTRBeam's
// 0x004eb5a7.
extern bool g_0092eabd;
void fn_004d8916(int param_1, int param_2, float param_3, int param_4, int param_5);

// HYPOTHESIS: returns the damage of a shot, as tTRBeam's 0x004eb5a7 does. The step adjustment
// comes from slot 111 with the ship's own ID when the ship passes the 0x00419c87 test.
// FUNCTION: STARFLEETOP 0x004def3d
int tFusionCannon::fn_004def3d()
{
	fn_0090be9c_type *source = g_0090be9c;
	int step = 1 - (int)(source->vfunction7() * g_0079a148 / source->field_20);
	float range = ((fn_004e20f4_field2c_type *)field_2c)->vfunction108(field_f4, 0);
	tEntityShip *ship = (tEntityShip *)vfunction33();
	int shift;
	if (ship && ship->fn_00419c87())
	{
		fn_004e20f4_field2c_type *systems = (fn_004e20f4_field2c_type *)field_2c;
		shift = systems->vfunction111(systems, ship->vfunction12());
	}
	else
		shift = ((fn_004e20f4_field2c_type *)field_2c)->vfunction110(0);
	step += shift;
	fn_004e5958_slot78_type *slot78 = ((fn_004e20f4_field2c_type *)field_2c)->vfunction78();
	if (step > 1 && slot78 != 0 && slot78->vfunction100() == 5)
		step--;
	if (vfunction35() && !gObject_0092deb4->vfunction57() && gObject_0092deb4->vfunction27() == 0 && step > 1)
		step--;
	int damage = fn_004df26c(step, range);
	if (g_0092eabd)
	{
		fn_004e2b02_ship_type *owner = (fn_004e2b02_ship_type *)vfunction33();
		int shipID = -1;
		if (owner != 0)
			shipID = owner->field_1c;
		// MATCH-ONLY: the cast; 0x004d8916 is claimed with its text parameter as an int.
		fn_004d8916(shipID, fTarget, field_f4, damage, (int)"Fusion");
	}
	// HYPOTHESIS: the entity is read as the ship type whose slot 31 (offset 0x7c) is the test.
	fn_004e2b02_ship_type *target = (fn_004e2b02_ship_type *)g_008e1060.fn_0042496f(fTarget);
	if (target != 0 && target->vfunction32())
		damage = vfunction101(damage, fTarget);
	return damage;
}
