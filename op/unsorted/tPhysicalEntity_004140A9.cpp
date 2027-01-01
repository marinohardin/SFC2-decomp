#include "Source/entity/entity_physical.h"
#include "Tiger/tstring.h"

// FUNCTION: STARFLEETOP 0x004140a9
// HYPOTHESIS: removes the entity ID from the threat list, shifting the later entries down.
void tPhysicalEntity::vfunction47(int aID)
{
	for (int i = field_0x184 - 1; i >= 0; i--)
	{
		if (field_0x180[i] == aID)
		{
			field_0x184 = field_0x184 - 1;
			for (int j = i; j < field_0x184; j++)
			{
				field_0x180[j] = field_0x180[j + 1];
			}
			return;
		}
	}
}

#include "unsorted/tEntityMgr.h"

extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x004140fc
// HYPOTHESIS: one pass over the threat list from its end: drops the IDs that no longer name an
// entity and moves the nearer entities towards the end. Each lookup is written twice, before its
// loop and at the loop's end: only then does the compiler keep the ID limit in a register, as
// the original does.
void tPhysicalEntity::vfunction48()
{
	if (field_0x184 <= 1)
		return;

	int i = field_0x184 - 1;
	if (i <= 0)
		return;

	tEntity *entity = g_008e1060.mFindID(field_0x180[i]);
	while (!entity)
	{
		i--;
		field_0x184 = field_0x184 - 1;
		if (i <= 0)
			return;
		entity = g_008e1060.mFindID(field_0x180[i]);
	}

	float distance = g_008e1060.mGetDistanceFromEntities(this, entity);
	while (true)
	{
		float d;
		while (true)
		{
			i--;
			if (i < 0)
				return;
			entity = g_008e1060.mFindID(field_0x180[i]);
			while (!entity)
			{
				field_0x184 = field_0x184 - 1;
				for (int j = i; j < field_0x184; j++)
				{
					field_0x180[j] = field_0x180[j + 1];
				}
				i--;
				if (i < 0)
					return;
				entity = g_008e1060.mFindID(field_0x180[i]);
			}
			d = g_008e1060.mGetDistanceFromEntities(this, entity);
			if (distance >= d)
				break;
			int temp = field_0x180[i];
			field_0x180[i] = field_0x180[i + 1];
			field_0x180[i + 1] = temp;
		}
		distance = d;
	}
}

// FUNCTION: STARFLEETOP 0x004141fe
int tPhysicalEntity::vfunction23()
{
	return field_0x1b4;
}

// FUNCTION: STARFLEETOP 0x00414205
float tPhysicalEntity::vfunction24()
{
	return (float)field_0x1b4 / field_0x1b8;
}

// The class is in unsorted/tEntity_Placeholder.h; empty lines keep the line numbers.
#include "unsorted/tEntity_Placeholder.h"








// FUNCTION: STARFLEETOP 0x0041455b
void fn_0041455b(int a, int b)
{
	new tEntity_Placeholder(a, b);
}

// HYPOTHESIS: the global's name is unknown; the path string is from the exe.
// FUNCTION: STARFLEETOP 0x004145f3
// FUNCTION: STARFLEETOP 0x004145e7
// FUNCTION: STARFLEETOP 0x004145d7
tString g_008e0d48 = "assets\\WeaponGroups\\";

// HYPOTHESIS: the global's name is unknown. Ten offsets, six of them given; tEntityShip's
// drawing code moves a model by each in turn.
// MATCH-ONLY: the list is a macro because tools/manifest.py reads a global's definition from one line.
#define OFFSETS_008E0CD0 \
{ \
	tPoint3(0.0f, 0.0f, 0.0f), \
	tPoint3(-2.0f, -2.0f, 0.0f), \
	tPoint3(2.0f, -2.0f, 0.0f), \
	tPoint3(0.0f, -3.0f, 0.0f), \
	tPoint3(-2.0f, -4.0f, 0.0f), \
	tPoint3(2.0f, -4.0f, 0.0f) \
}

// FUNCTION: STARFLEETOP 0x00414602
tPoint3 g_008e0cd0[10] = OFFSETS_008E0CD0;
