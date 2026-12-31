// Unit:      unsorted/tAIHETOfficer.cpp
// Functions: 0x00517f43 to 0x00517f6e, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAICaptain.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tHelmOfficerSystem.h"
#include "unsorted/tObject_0096eca8.h"
#include "unsorted/fn_0090be9c_type.h"

extern tEntityMgr g_008e1060;

int fn_00454339(short);

#include "unsorted/g_0096d858_Owner.h"

// HYPOTHESIS: a global at 0x0096e388; its name is not known.
// FUNCTION: STARFLEETOP 0x00517f08
// FUNCTION: STARFLEETOP 0x00517f19
g_0096d858_Owner g_0096e388;

extern const float g_00795d30;
extern const float g_007afda8;

// HYPOTHESIS: a global at 0x0096e380; its name is not known.
// FUNCTION: STARFLEETOP 0x00517f30
float g_0096e380 = g_00795d30 - g_007afda8;

// MATCH-ONLY: the members are stored by offset, as in the function below.
// FUNCTION: STARFLEETOP 0x00517f43
tAIHETOfficer::tAIHETOfficer(int aShipID) : tAIOfficer(aShipID)
{
	*(float *)((char *)this + 0x14) = 0.0f;
	*(float *)((char *)this + 0x18) = 0.0f;
	*(bool *)((char *)this + 0x1c) = false;
	*(float *)((char *)this + 0x20) = 0.0f;
}

// HYPOTHESIS: decides on a high energy turn: the damage expected at the target now against the
// damage after the turn, weighed with the helm officer's chance to make it.
// MATCH-ONLY: the members at +0x14 to +0x20, read by offset. The object is 0x24 bytes, but
// declaring them lowers the partial score of tAICaptain's constructor (see the class).
// FUNCTION: STARFLEETOP 0x00517f6e
void tAIHETOfficer::vfunction2(int *param_1, int param_2)
{
	*(bool *)((char *)this + 0x1c) = false;
	if (fField08 && param_2 != -1 && fField0c >= 0.3 && g_0090be9c->fn_004105b4() <= fField0c)
	{
		*(float *)((char *)this + 0x18) = 0.0f;
		*(float *)((char *)this + 0x14) = 0.0f;
		tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f(fShipID);
		tEntityShip *target = (tEntityShip *)g_008e1060.fn_0042496f(param_2);
		if (ship && target)
		{
			tHelmOfficerSystem *helm = (tHelmOfficerSystem *)((tObject_0042496f *)ship)->field_0xad4->vfunction80();
			if (helm)
			{
				double now = g_0090bef0;
				// HYPOTHESIS: the original tests only the low byte of 0x0043bfc1's result.
				if (now - *(float *)((char *)this + 0x20) > helm->fn_0043c50f() &&!(char)helm->fn_0043bfc1())
				{
					fn_004288d1_Object *object = ship->fn_004156e3();
					int kind = object->fn_00428bda(fShipID, param_2);
					if (kind != 0 && kind != 1 && kind != 9 && kind != 8 && kind != 2)
					{
						float chance = helm->fn_0043c547();
						float distance = gObject_0096eca8.fn_00528fbc(fShipID, param_2);
						float most;
						float current = fn_0051a0b1(kind, distance, 0.0f, ship, target, &most);
						float turned = fn_0051a0b1(0, distance, 0.0f, ship, target, &most);
						if (chance >= 0.9 && turned != 0.0f)
						{
							float ratio = turned / most;
							int bits = fn_00454339(0x2000 - gObject_0096eca8.fn_00528ed7(param_2, fShipID));
							int shield = 0;
							for (; bits; bits >>= 1)
								shield++;
							int strength = target->fn_004156b8(shield - 1);
							if (turned - strength > 25.0f && ratio * chance > 0.7f &&
								((1.0f - chance) * 2.0f + 1.25f) * current < turned)
							{
								*(float *)((char *)this + 0x18) = helm->fn_0043beed();
								if (*(float *)((char *)this + 0x18) != 0.0f)
									*(bool *)((char *)this + 0x1c) = true;
							}
						}
					}
				}
			}
		}
	}
}
