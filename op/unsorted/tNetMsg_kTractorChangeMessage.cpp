// Unit:      unsorted/tNetMsg_kTractorChangeMessage.cpp

#include "unsorted/fn_00454fc9_Object.h"
#include "unsorted/tEntityShip.h"	// tTractorSystem
#include "unsorted/tEntityMgr.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tNetMsg_kTractorChangeMessage.h"

extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x00454fc9
int fn_00454fc9_Object::fn_00454fc9()
{
	int count = vfunction11();
	if (count < 0)
		count = 0;
	return count;
}

// FUNCTION: STARFLEETOP 0x00454fd5
int fn_00454fc9_Object::fn_00454fd5()
{
	int count = vfunction10();
	if (count < 0)
		count = 0;
	return count;
}

// FUNCTION: STARFLEETOP 0x00454fe1
void fn_00454fc9_Object::fn_00454fe1()
{
	int level = (int)fieldE4;
	if (level < 0)
	{
		level = 0;
		fieldE4.vfunction4(0);
	}
	if (level > fn_00454fd5())
	{
		level = fn_00454fd5();
		fieldE4.vfunction4((float)level);
	}
	fieldE4.vfunction3((float)level);
}

// FUNCTION: STARFLEETOP 0x00455058
void fn_00454fc9_Object::fn_00455058(float value)
{
	// MATCH-ONLY: the local makes the argument load ahead of the prologue's copy of this.
	float level = value;
	tMinMaxFloat *target = &fieldE4;
	target->vfunction3(level + 0.5);
	fn_00454fe1();
}

// HYPOTHESIS: brings the beams in line with the system's level: lets go of targets that are
// gone, lets go of the last ones while too many are held, then takes hold of near ones from the
// ship's second list.
// FUNCTION: STARFLEETOP 0x004552cf
void tTractorSystem::fn_004552cf(bool param_1)
{
	tPhysicalEntity *ship = (tPhysicalEntity *)vfunction33();
	if (!ship)
		return;

	int level = (int)field_108;
	int *held = ship->field_0x100;
	int extra = 0;
	int count = ship->field_0x10c;
	int i;
	for (i = 0; i < count; i++)
	{
		if (held[i] != field_124 && g_008e1060.mFindID(held[i]) && ship->vfunction59() == -1)
		{
			if (!g_008e1060.fn_0042496f(held[i]))
				extra++;
		}
		else if (!g_008e1060.mFindID(held[i]) || ship->vfunction59() != -1)
		{
			tNetMsg_kTractorChangeMessage msg;
			msg.fID = held[i];
			msg.fOn = false;
			gNetControl.mQueueMsg(&msg, 0x11, vfunction37(), 0.0);
			level--;
		}
	}

	if (!param_1)
	{
		fn_owner_slot79_result *other = field_2c->vfunction80();
		if (level > 0 && ((other && other->fn_0043c019() == 1) || ship->vfunction32() == true ||
			ship->vfunction59() != -1 || (field_2c && field_2c->vfunction44() == true)))
			level = 0;
	}

	for (i = count - 1; extra > level && i < count && i >= 0; i--)
	{
		if (held[i] != field_124)
		{
			tNetMsg_kTractorChangeMessage msg;
			msg.fID = held[i];
			msg.fOn = false;
			gNetControl.mQueueMsg(&msg, 0x11, vfunction37(), 0.0);
			extra--;
		}
	}

	if (extra < level)
	{
		int *targets = ship->field_0x180;
		int team = ship->fTeam;
		if (targets)
		{
			int targetCount = ship->field_0x184;
			if (targetCount)
			{
				for (int j = 0; j < targetCount; j++)
				{
					tPhysicalEntity *entity = (tPhysicalEntity *)g_008e1060.fn_004249d3(targets[j]);
					if (entity && !gObject_0090be60->fn_00427623(targets[j], team))
					{
						if (g_008e1060.mGetDistanceFromEntities(ship, entity) >= 5.0f)
							break;
						if ((entity->fClassification & 4) && entity->vfunction31() == true)
						{
							bool found = false;
							for (int k = 0; k < count; k++)
							{
								if (held[k] == targets[j])
								{
									found = true;
									k = count;
								}
							}
							if (!found)
							{
								tNetMsg_kTractorChangeMessage msg;
								msg.fID = targets[j];
								msg.fOn = true;
								g_0084b47c->vfunction7(0x2c, vfunction37());
								gNetControl.mQueueMsg(&msg, 0x11, vfunction37(), 0.0);
								extra++;
								if (extra >= level)
									break;
							}
						}
					}
				}
			}
		}
	}
}
