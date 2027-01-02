// Unit:      unsorted/fn_0043C000.cpp
// Functions: 0x0043c0f2 to 0x0043c547, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// First: tEntity.h declares tNetMsg as a class, and the first declaration names the symbol.
#include "Source/network/NetMsgClass.h"
#include "unsorted/tHelmOfficerSystem.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tScrollText_Base.h"
#include "unsorted/tObject_0040ce21.h"

extern tEntityMgr g_008e1060;
extern tScrollText_Base* g_0096908c;
// HYPOTHESIS: data the scrolling text takes by address as its second argument; its type is not
// known, and tScrollText_Base declares that argument as a long.
extern const char g_0079b098[];
extern float g_0090bee0;
extern double g_0090bef0;
void fn_004cbd87(const char* spec, int index, tString& result);

// HYPOTHESIS: ends a running manoeuvre at the next step (the members are tHelmOfficerSystem's).
// FUNCTION: STARFLEETOP 0x0043c0f2
void tObject_0043c0f2::fn_0043c0f2()
{
	tHelmOfficerSystem *helm = (tHelmOfficerSystem *)this;
	if (helm->field_ed)
		helm->field_e8 = helm->field_e4;
}

// HYPOTHESIS: steps the manoeuvre 0x0043bdb6 starts by the elapsed time: field_ec while it
// charges, field_ed while it runs. A failed roll breaks the ship down.
// FUNCTION: STARFLEETOP 0x0043c108
void tHelmOfficerSystem::fn_0043c108(float param_1)
{
	tEntityShip *ship = (tEntityShip *)vfunction33();
	if (field_ed)
	{
		field_e8 += param_1;
		if (field_e8 >= field_e4 && field_144 == 1)
		{
			field_144 = 0;
			field_ed = 0;
			if (ship)
				ship->fn_00419d71(0);
			(&field_100)->vfunction3(0.0f);
		}
		else if (field_c8 == true && field_e8 >= field_d8)
		{
			field_c8 = false;
			field_144 = 1;
			fn_0043c60e(0);
		}
		else
			(&field_100)->vfunction3((field_e4 - field_e8) / field_e4);
	}
	else if (field_ec)
	{
		field_e0 += param_1;
		if (field_e0 >= field_d0 && field_c8 == true && field_144 == 1)
		{
			field_ec = 0;
			tMinMaxFloat *value = &field_100;
			value->vfunction3(1.0f);
			field_144 = 0;
			field_ed = 1;
			vfunction33_result *owner = ((tIndividualShipSystem *)field_28)->vfunction33();
			g_0084b47c->vfunction7(0x37, owner->field_1c);
		}
		else if (field_c8 == false && field_e0 >= field_d4)
		{
			field_c8 = true;
			float roll = g_0090be9c->fn_004105b4();
			field_144 = 1;
			if (fn_0043c547() < roll)
			{
				fn_0043c60e(0);
				field_ec = 0;
				field_d0 = 0.0f;
				field_e4 = 0.0f;
				tMinMaxFloat *value = &field_100;
				value->vfunction3(0.0f);
				field_c8 = false;
				fn_0043c6d6();
				fn_0043c653(1);
				value->vfunction3(0.0f);
				float step = 0.16666667f;
				field_bc -= step;
				if (field_bc < step)
					field_bc = step;

				static tObject_0040ce21 marker("Bootlegger, Caught");

				int id = field_2c->vfunction108()->field_1c;
				if (((tObject_00525081 *)&g_008e1060)->fn_00525081() == id)
				{
					g_0096908c->vfunction7("...", (long)g_0079b098);
					g_0096908c->vfunction7("...", (long)g_0079b098);
					tString text;
					fn_004cbd87("Hullwarning", 0, text);
					g_0096908c->vfunction7(text.mCharStr(), (long)g_0079b098);
					int ownerID = ((tIndividualShipSystem *)field_28)->vfunction33()->field_1c;
					g_0084b47c->vfunction7(0x3a, ownerID);
				}
			}
			else
			{
				fn_0043c60e(1);
				(&field_100)->vfunction3(field_e0 / field_e4);
			}
			field_b8--;
			if (field_b8 <= 0)
			{
				field_b8 = 1;
				field_c0 = 0.0f;
			}
		}
		else
		{
			float level = field_e0 / field_e4;
			(&field_100)->vfunction3(level);
		}
	}

	if (((tShipSystems *)ship->field_ad4)->vfunction44())
	{
		field_cc += g_0090bee0;
		if (field_cc >= 1.0)
		{
			field_cc = 0.0f;
			fn_0043c653(0);
		}
	}
	if (!field_f8 && g_0090bef0 >= field_f0)
		field_f8 = 1;
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0043c4e1 _$E15

// HYPOTHESIS: a helm officer's member under the class its callers use.
// FUNCTION: STARFLEETOP 0x0043c4e2
float fn_owner_slot79_result::fn_0043c4e2()
{
	tHelmOfficerSystem *helm = (tHelmOfficerSystem *)this;
	tEntityShip *ship = (tEntityShip *)helm->vfunction33();
	if (((tShipSystems *)ship->field_ad4)->vfunction44())
		return helm->field_cc;
	return 1.0f;
}

// FUNCTION: STARFLEETOP 0x0043c50f
float tHelmOfficerSystem::fn_0043c50f()
{
	float factor = 1.0f;
	switch (field_80)
	{
	case 4:
		factor = 0.5f;
		break;
	case 5:
		factor = 0.5f;
		break;
	case 2:
		factor = 1.1f;
		break;
	case 1:
		factor = 1.25f;
		break;
	}
	return factor * 0.15f;
}

// FUNCTION: STARFLEETOP 0x0043c547
float tHelmOfficerSystem::fn_0043c547()
{
	return field_b8 * field_c0 + field_c4 + field_bc;
}
