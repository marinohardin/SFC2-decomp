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
// FUNCTION: STARFLEETOP 0x004145e7
// FUNCTION: STARFLEETOP 0x004145d7
tString g_008e0d48 = "assets\\WeaponGroups\\";

// HYPOTHESIS: the globals at 0x008e0cd0 are a table of vectors; names unknown.
extern float g_008e0cd0[36];

// FUNCTION: STARFLEETOP 0x00414602
void fn_00414602()
{
	g_008e0cd0[0] = 0.0f;
	g_008e0cd0[1] = 0.0f;
	g_008e0cd0[6] = 2.0f;
	g_008e0cd0[2] = 0.0f;
	g_008e0cd0[10] = -3.0f;
	g_008e0cd0[15] = 2.0f;
	g_008e0cd0[3] = -2.0f;
	g_008e0cd0[4] = -2.0f;
	g_008e0cd0[5] = 0.0f;
	g_008e0cd0[7] = -2.0f;
	g_008e0cd0[8] = 0.0f;
	g_008e0cd0[9] = 0.0f;
	g_008e0cd0[11] = 0.0f;
	g_008e0cd0[12] = -2.0f;
	g_008e0cd0[13] = -4.0f;
	g_008e0cd0[14] = 0.0f;
	g_008e0cd0[16] = -4.0f;
	g_008e0cd0[17] = 0.0f;
	for (int i = 18; i < 30; i++)
		g_008e0cd0[i] = 0.0f;
}
