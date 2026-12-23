#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tMaulerBeam.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tScrollText_Base.h"

extern tEntityMgr g_008e1060;
extern tScrollText_Base* g_0096908c;
// HYPOTHESIS: the colour of the warning's text, as in tESG2.cpp.
extern const unsigned char g_007a7d10[];

// FUNCTION: STARFLEETOP 0x004e1c06
int tMaulerBeam::vfunction136(char param_1)
{
	if (!vfunction134())
		return 8;
	// HYPOTHESIS: field_2c is the ship's systems, as 0x0043e78a reads its own.
	fn_owner_slot79_result *other = ((fn_owner_type *)field_2c)->vfunction80();
	if (other != 0 && other->fn_0043c019())
	{
		int id = ((fn_owner_type *)field_2c)->vfunction108()->field_1c;
		if (((tObject_00525081 *)&g_008e1060)->fn_00525081() == id)
			g_0096908c->vfunction6("ErraticMauler", (long)g_007a7d10, 0.25f);
		return 4;
	}
	bool fired = false;
	int result;
	int count = 0;
	while ((result = fn_004d87e3(0)) == 0x200)
	{
		if (field_3c < field_38 || vfunction106() <= 0)
		{
			result = 8;
			break;
		}
		if (fTarget == -1)
		{
			result = 0x40;
			break;
		}
		if (!vfunction132(0))
		{
			result = 4;
			break;
		}
		if (!vfunction64())
		{
			result = 0x20;
			break;
		}
		int status = vfunction133();
		if (status != 0)
		{
			result = (status >= 0) + 1;
			break;
		}
		float value = fn_004d786e();
		vfunction103();
		fn_004e1ae2(value);
		fired = true;
		vfunction65(field_fc);
		vfunction147();
		++count;
		if (!param_1 || count >= 5)
			break;
	}
	if (fired)
		return 0;
	else
		return result;
}

// FUNCTION: STARFLEETOP 0x004e1d96
// FUNCTION: STARFLEETOP 0x004e1d8c
tMauler_Creator g_Mauler_Creator;
