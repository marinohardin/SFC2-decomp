// Unit:      unsorted/tNetMsg_kTractorChangeMessage.cpp

#include "unsorted/fn_00454fc9_Object.h"
#include "unsorted/tEntityShip.h"	// tTractorSystem
#include "unsorted/tEntityMgr.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tNetMsg_kTractorChangeMessage.h"

extern tEntityMgr g_008e1060;

// HYPOTHESIS: tells the held target that the beam is off.
// FUNCTION: STARFLEETOP 0x00454eca
void tTractorSystem::fn_00454eca()
{
	tNetMsg_kTractorChangeMessage msg;
	msg.fID = field_124;
	msg.fOn = false;
	msg.fValue = false;
	gNetControl.mQueueMsg(&msg, 0x11, vfunction37(), 0.0);
}

// HYPOTHESIS: tells the present holder that its beam is off, and forgets it.
// FUNCTION: STARFLEETOP 0x00454f0a
void tTractorSystem::fn_00454f0a()
{
	tNetMsg_kTractorChangeMessage msg;
	msg.fID = vfunction37();
	msg.fOn = false;
	msg.fValue = false;
	gNetControl.mQueueMsg(&msg, 0x11, field_144, 0.0);
	field_144 = -1;
	field_148 = -1;
}

// HYPOTHESIS: sends the target the beam's present strength and plays a sound.
// FUNCTION: STARFLEETOP 0x00454f5b
void tTractorSystem::fn_00454f5b()
{
	tNetMsg_kTractorChangeMessage msg;
	msg.fID = field_124;
	msg.fOn = true;
	int strength = field_c4;
	// MATCH-ONLY: the low byte of the strength goes in as it is; a conversion to fValue's bool
	// would test it for zero.
	(char &)msg.fValue = (char)strength;
	field_e0 = strength;
	gNetControl.mQueueMsg(&msg, 0x11, vfunction37(), 0.0);
	g_0084b47c->vfunction7(0x2c, vfunction37());
}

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

// FUNCTION: STARFLEETOP 0x00455083
float tTractorSystem::vfunction70()
{
	field_34 = 0.0f;
	return 0.0f;
}

// FUNCTION: STARFLEETOP 0x0045508f
unsigned tTractorSystem::mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode)
{
	tRepairableShipSystem::mStreamOutSystemSpecificData(s, aFlags, mode);
	if ((aFlags & 8) > 0)
		aFlags = vfunction24((int)&s, aFlags, mode);
	else if ((aFlags & 0x20) > 0)
	{
	}
	else if ((aFlags & 0x80) > 0)
		aFlags = vfunction24((int)&s, aFlags, mode);
	else if ((aFlags & 0x40) > 0)
		aFlags = vfunction24((int)&s, aFlags, mode);
	return aFlags;
}

// HYPOTHESIS: drops the second argument.
// FUNCTION: STARFLEETOP 0x004550d5
float tTractorSystem::vfunction90(float param_1, int param_2)
{
	return tRepairableShipSystem::vfunction90(param_1, 0);
}

// HYPOTHESIS: at intervals, lets go when the ship cannot hold a beam, brings the beams in line
// with the level (0x004552cf) and keeps the beam's sound going while it is on.
// FUNCTION: STARFLEETOP 0x004550e7
void tTractorSystem::vfunction39(float param_1)
{
	field_50 += param_1;
	double now = g_00c7c148;
	if (now - field_48 >= 25000.0)
	{
		fn_0090be9c_type *source = g_0090be9c;
		field_48 = (double)source->vfunction7() / (double)source->field_20 * 25000.0 + now;
		param_1 = field_50;
		field_50 = 0.0f;
		tRepairableShipSystem::vfunction39(param_1);

		field_2c->vfunction108();
		bool able = true;
		if (field_2c->vfunction44())
		{
			fn_owner_slot79_result *other = field_2c->vfunction80();
			if (other && other->fn_0043c4e2() < 0.25f)
				able = false;
		}

		tEntityShip *target = (tEntityShip *)g_008e1060.fn_0042496f(field_124);
		field_2c->vfunction108();
		if (target)
			target->field_ad4->vfunction75();

		if (((tEntityShip *)vfunction33())->vfunction32() && field_138 == 0)
			vfunction63();
		if ((field_45 && field_10 <= 0) || !able)
			vfunction63();
		if (field_108 > 0.0f && field_10 <= 0)
			field_108 = 0.0f;

		bool &ready = field_80;
		if (!ready)
			ready = true;
		fn_004552cf(false);

		if (field_128 && target && field_138 == 0 && field_14c != 1)
		{
			if (!field_140 || !g_0084b47c->vfunction5(field_140))
				field_140 = g_0084b47c->vfunction7(0x36, vfunction37());
		}
		else
		{
			int &handle = field_140;
			if (handle)
			{
				g_0084b47c->vfunction8(handle);
				handle = 0;
			}
		}
	}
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
