// Unit:      unsorted/tAIHitAndRunOfficer.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAICaptain.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tObject_0042496f_member96.h"
#include "unsorted/tShadowBase.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tTransporterSystem.h"
#include "unsorted/fn_0090be9c_type.h"

extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x00518231
void tAIHitAndRunOfficer::vfunction2(int *param_1, int param_2)
{
	field_0x2c = 0.0f;
	field_0x34 = 0;
	field_0x35 = 0;
	if (!fField08 || param_2 == -1)
		return;
	tObject_0042496f *target = (tObject_0042496f *)g_008e1060.fn_0042496f(param_2);
	if (!target)
		return;
	tObject_0042496f *other = (tObject_0042496f *)g_008e1060.fn_0042496f(param_2);
	if (((tEntityShip *)other)->fn_00419c87() || other->field_0x874 == 1)
		return;
	if (fField0c < 0.3 || g_0090be9c->fn_004105b4() > fField0c)
		return;
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
	if (!ship || g_008e1060.mGetDistanceFromEntities((tEntity *)ship, (tEntity *)target) > 59.0f)
		return;
	tObject_0042496f_member96 *cloak = ship->field_0xad4->vfunction96();
	bool flag;
	if (cloak && cloak->vfunction102(&flag))
		return;
	tTransporterSystem *transporter =
		(tTransporterSystem *)((tShipSystems *)ship->field_0xad4)->vfunction88();
	fn_004a9803_Object *marines =
		(fn_004a9803_Object *)((tShipSystems *)ship->field_0xad4)->vfunction84();
	if (!transporter || !marines)
		return;
	field_0x38 = param_2;
	int available = marines->fn_004380e2(1);
	if (available <= 0)
		return;
	fn_0051bccb(param_2);
	if (field_0x18 == 0 && !field_0x1c && (!field_0x1d || field_0x20 == 0.0f))
	{
		int count = transporter->fn_00455db3();
		for (int i = 0; i < count; i++)
		{
			if (transporter->fn_00455db8(i) == 1)
			{
				field_0x34++;
				if (field_0x34 >= available)
					break;
			}
		}
	}
	field_0x2c = 0.0f;
	field_0x30 = field_0x34 ? field_0x34 * 0.6f : 0.0f;
}

// FUNCTION: STARFLEETOP 0x005183e6
float tAIHitAndRunOfficer::vfunction3_for_tExtraEnergyRequest()
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
	// HYPOTHESIS: 0x13 is a kind of ship that asks for no power here.
	if (ship->field_0x870 == 0x13)
		return 0.0f;
	return field_0x2c;
}

// FUNCTION: STARFLEETOP 0x0051840c
bool tAIHitAndRunOfficer::fn_005240fa(float amount)
{
	tEnergyRequest::fn_005240fa(amount);
	field_0x35++;
	bool more = field_0x35 < field_0x34;
	return more;
}
