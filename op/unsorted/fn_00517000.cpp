// Unit:      unsorted/fn_00517000.cpp
// Functions: 0x005171b6 to 0x00517edc, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// MATCH-ONLY: declares tPoint3's operator!=, which 0x0051729a calls.
#define tvectormath_all_members
#define tAIHelmOfficer_ROWS

#include <string.h>

// MATCH-ONLY: 0x0051729a clears and copies the four floats at 0x12c in line (four stosd, four
// movsd), as fn_00520ECF.cpp's constructor does.
#pragma intrinsic(memset, memcpy)

#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/fn_00514f8b_owner.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tMissionMap.h"
#include "unsorted/tObject_008f5170.h"
#include "unsorted/tObject_0096eca8.h"

extern tEntityMgr g_008e1060;
float fn_00412f28();

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005171b6_owner
{
public:
	void fn_005171b6();

	char	pad00[0x60];
	int	m_60;
	int	m_64;
};

// FUNCTION: STARFLEETOP 0x005171b6
void fn_005171b6_owner::fn_005171b6()
{
	m_64 = 1;
	m_60 = 3;
}

// FUNCTION: STARFLEETOP 0x005171c5
void tAIHelmOfficer::fn_005171c5()
{
	field_0x69 = false;
	switch (field_0x70)
	{
	case 0:
		switch (field_0x6c)
		{
		case 0:
			field_0x64 = field_0x60 = 2;
			break;
		case 1:
		case 2:
			field_0x64 = field_0x60 = 1;
			break;
		case 3:
			((fn_005171b6_owner *)this)->fn_005171b6();
			break;
		case 4:
		case 5:
			field_0x64 = field_0x60 = 3;
			break;
		}
		break;
	case 1:
		switch (field_0x6c)
		{
		case 1:
			field_0x60 = 2;
			field_0x64 = 1;
			break;
		case 2:
		case 3:
			field_0x64 = field_0x60 = 1;
			break;
		case 0:
		case 4:
		case 5:
			field_0x64 = field_0x60 = 3;
			break;
		}
		break;
	case 2:
		switch (field_0x6c)
		{
		case 1:
		case 2:
			field_0x64 = field_0x60 = 1;
			break;
		case 3:
			((fn_005171b6_owner *)this)->fn_005171b6();
			break;
		case 0:
		case 4:
		case 5:
			field_0x64 = field_0x60 = 3;
			break;
		}
		break;
	case 3:
		switch (field_0x6c)
		{
		case 0:
			field_0x69 = true;
			field_0x64 = field_0x60 = 2;
			break;
		case 1:
		case 2:
			field_0x64 = field_0x60 = 1;
			break;
		case 3:
			((fn_005171b6_owner *)this)->fn_005171b6();
			break;
		case 4:
		case 5:
			field_0x64 = field_0x60 = 3;
			break;
		}
		break;
	case 4:
		switch (field_0x6c)
		{
		case 0:
		case 1:
		case 2:
			field_0x64 = field_0x60 = 1;
			break;
		case 3:
			((fn_005171b6_owner *)this)->fn_005171b6();
			break;
		case 4:
		case 5:
			field_0x64 = field_0x60 = 3;
			break;
		}
		break;
	case 5:
		switch (field_0x6c)
		{
		case 0:
		case 1:
		case 2:
			field_0x64 = field_0x60 = 1;
			break;
		case 3:
		case 4:
			field_0x64 = field_0x60 = 3;
			break;
		case 5:
			field_0x60 = 2;
			field_0x64 = 3;
			break;
		}
		break;
	}
}

// HYPOTHESIS: rates the four headings for the update: field_0x12c gets a value per heading, below
// zero for one the ship should not take, by what stands in the way, the map's edge and the
// target's distance on each. The names of the locals are guesses.
// FUNCTION: STARFLEETOP 0x0051729a
void tAIHelmOfficer::fn_0051729a(bool aHasTarget)
{
	tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f(field_0x20);
	float speed = ship->vfunction63();
	field_0x50 = false;
	int best = 0;
	memset(field_0x12c, 0, 4 * sizeof(float));
	float distance = 0.0f;
	int targetID = -1;
	float bestValue = -1.0f;
	if (ship->vfunction63() == 0.0)
		return;
	if (aHasTarget)
		distance = gObject_0096eca8.fn_0052944d(0.0f, (int *)&field_0x98_array[2]);
	else
		targetID = ship->vfunction12();
	std::vector<tPhysicalEntity *> *entities = gObject_008f5170.fn_004255b5(field_0x28, 300.0f);
	int count = entities->size();
	tPhysicalEntity *blocker = 0;
	float values[1][4];
	int i;
	for (i = 0; i < 1; i++)
	{
		values[i][0] = -1.0f;
		for (int j =0; j < 4; j++)
		{
			float time = 0.0f;
			if (field_0x140)
				time = field_0x150 * 10.0f / ship->vfunction63();
			bool nearestInside = false;
			float nearest = 300.0f;
			values[i][j] = 0.0f;
			for (int k = 0; k < count; k++)
			{
				tPhysicalEntity *entity = (*entities)[k];
				bool check = false;
				bool inside = false;
				bool special = false;
				float radius = 0.0f;
				float range = 0.0f;
				if (entity->fClassification & 8)
				{
					special = true;
					tEntity *self = (tEntity *)g_008e1060.fn_0042496f(field_0x20);
					if (!self)
						return;
					float gap = g_008e1060.mGetDistanceFromEntities(self, entity);
					if (entity->vfunction14() + 30.0f < gap)
					{
						check = true;
						radius = 0.0f;
						inside = false;
						range = 0.0f;
					}
					else
					{
						radius = entity->vfunction14();
						range = 30.0f;
						check = true;
						inside = true;
					}
				}
				if ((ship->fClassification & 2) && (entity->fClassification & 2))
				{
					tEntityShip *other = (tEntityShip *)g_008e1060.fn_0042496f(entity->fID);
					if (!other)
						return;
					if (other->field_874 >= 13 && other->field_874 <= 16 && field_0x13c == 10
						&& field_0x18 == 2)
					{
						if (entity->fCurrPos != fn_005462d0())
							entity->vfunction14();
						break;
					}
				}
				if (!special && (entity->fProperties & 8))
				{
					check = true;
					radius = entity->vfunction14();
					range = radius * 0.1f;
					inside = true;
				}
				else if (entity->fClassification & 0x4000)
				{
					check = true;
					radius = 0.0f;
					range = fn_00412f28() + 2.0;
				}
				else if (entity->fClassification & 0x8000)
				{
					g_008e1060.fn_004249d3(field_0x20);
					check = true;
					radius = 100.0f;
					range = 20.0f;
					inside = true;
				}
				else if (field_0x13c == 0x1f && entity->fID == field_0x54)
				{
					check = true;
					radius = entity->vfunction14();
					range = 40.0f;
					inside = true;
				}
				if (field_0x13c != 0x1f || entity->fID != field_0x54)
				{
					if (range < 3.0)
						range = 3.0f;
					else if (range > 10.0)
						range = 10.0f;
				}
				if (!special && field_0x13c == 0x17 && field_0x54 == entity->fID)
					range = 3.5f;
				if (check)
				{
					tObject_00528a11 selector(field_0x20, i, j, entity->fID, 1);
					float closest = gObject_0096eca8.fn_0052944d(0.0f, (int *)&selector);
					float when = gObject_0096eca8.fn_0052954f(0.0f, range, (int *)&selector);
					if (range + radius < closest)
					{
						if (!field_0x50)
						{
							if (when < 0.9f)
								values[i][j] = -1.0f;
							else if (j == 0 && field_0x140 && time < 0.9 && time > 0.1)
							{
								tPoint3 position = ship->fCurrPos;
								short heading = ship->field_0x90;
								ship->fn_00417d3f(field_0x80);
								ship->field_0x90 = field_0x14e;
								tObject_00528a11 ahead(field_0x20, i, 2, entity->fID, 1);
								if (gObject_0096eca8.fn_0052954f(0.0f, range, (int *)&ahead) < 0.9f)
									values[i][j] = -1.0f;
								ship->fn_00417d3f(position);
								ship->field_0x90 = heading;
							}
						}
					}
					else
					{
						float gap = closest - radius;
						if (!field_0x50 || (gap < nearest && (inside || !nearestInside))
							|| (inside && !nearestInside))
						{
							field_0x50 = true;
							nearest = gap;
							nearestInside = inside;
							blocker = entity;
						}
					}
				}
			}
			if (!aHasTarget)
			{
				ship->vfunction13(field_0x20);
				if (field_0x98_array[i * 4 + j].field_0x10 == -1)
					field_0x98_array[i * 4 + j].field_0x10 = field_0x20;
			}
			if (!field_0x50)
			{
				if (values[i][j] >= 0.0f)
				{
					bool holding = false;
					if (ship->fn_00419c87() || ship->field_874 == 1)
						holding = ((tObject_0042496f *)ship)->field_0xad4->vfunction165() == field_0x54;
					if (distance < 20.0f && (aHasTarget || field_0x18 != 2) && !holding)
						values[i][j] = 0.0f;
					else
					{
						float start = 0.0f;
						float value = gObject_0096eca8.fn_00529485(start, field_0x98_array[i * 4 + j]);
						values[i][j] = value;
						if (value < field_0x38)
							values[i][j] = field_0x38 - value + field_0x38;
					}
					if (values[i][j] < bestValue || bestValue < 0.0f)
					{
						bestValue = values[i][j];
						best = j;
					}
				}
			}
			if (field_0x50)
			{
				field_0x154 = false;
				field_0x155 = false;
				bestValue = -1.0f;
				for (int j =1; j < 4; j++)
				{
					tObject_00528a11 selector(field_0x20, 0, j, blocker->fID, 1);
					float start = 0.05f;
					float value = gObject_0096eca8.fn_00529485(start, selector);
					values[0][j] = value;
					if (value >= bestValue || bestValue < 0.0f)
					{
						bestValue = value;
						best = j;
					}
				}
				field_0x12c[0] = -1.0f;
				for (i = 0; i < 1; i++)
				{
					for (int j =1; j < 4; j++)
					{
						if (best == j)
							field_0x12c[j + i * 4] = 1.0f;
						else
							field_0x12c[j + i * 4] = -1.0f;
					}
				}
				if (!aHasTarget)
					ship->vfunction13(targetID);
				return;
			}
		}
	}
	if (field_0x13c != 11 && field_0x13c != 5)
	{
		bool holding = ship->fn_00419c87() || ship->field_874 == 1;
		tMapPoint size = tMissionMap::mGetMapDimension();
		size.x--;
		size.y--;
		for (i = 0; !holding && i < 1; i++)
		{
			for (int j =0; j < 4; j++)
			{
				tObject_00528ddb *path = gObject_0096eca8.fn_00528ddb(field_0x20, i, j, 0);
				tMapPoint square;
				square = g_0090b734->dc_ConvertLocationToSquare(path->fn_00527c51());
				if (square.x <= 1 || square.y <= 1 || square.x >= size.x || square.y >= size.y)
					values[i][j] = -1.0f;
			}
		}
	}
	bool useValues = !aHasTarget;
	for (i = 0; i < 1; i++)
	{
		for (int j =0; j < 4; j++)
		{
			if (values[i][j] >= 0.0f)
				field_0x12c[j + i * 4] = 0.0f;
			else
				field_0x12c[j + i * 4] = -1.0f;
		}
	}
	bool same = false;
	if (field_0x5c == 1)
	{
		if (field_0x6c == field_0x74[0] && field_0x60 != -1)
		{
			if (field_0x70 == field_0x74[1])
				same = true;
			else
				field_0x7c = 0;
		}
		else
		{
			field_0x7c = 0;
			switch (field_0x6c)
			{
			case 0:
				field_0x64 = field_0x60 = 2;
				break;
			case 1:
			case 2:
				field_0x64 = field_0x60 = 1;
				break;
			case 3:
				((fn_005171b6_owner *)this)->fn_005171b6();
				break;
			case 4:
			case 5:
				field_0x64 = field_0x60 = 3;
				break;
			}
		}
		field_0x69 = field_0x6c == 0 && field_0x70 == 3;
		field_0x68 = field_0x69 && distance <= 5.0;
	}
	else if (field_0x5c == 2)
	{
		if (field_0x74[1] == field_0x70 && field_0x74[0] == field_0x6c && field_0x60 != -1)
			same = true;
		else
		{
			field_0x7c = 0;
			fn_005171c5();
		}
		field_0x68 = field_0x69 && distance <= 5.0;
	}
	if (same)
	{
		field_0x7c++;
		if (field_0x7c > 5)
		{
			field_0x6c = 2;
			int shields[6];
			shields[0] = ship->fn_004156b8(0);
			shields[5] = ship->fn_004156b8(1);
			shields[4] = ship->fn_004156b8(2);
			shields[3] = ship->fn_004156b8(3);
			shields[2] = ship->fn_004156b8(4);
			shields[1] = ship->fn_004156b8(5);
			int strongest = 0;
			int weakest = 65000;
			for (i = 0; i < 6; i++)
			{
				if (shields[i] > strongest)
					strongest = shields[i];
				if (shields[i] < weakest && shields[i] != 0)
					weakest = shields[i];
			}
			strongest /= 2;
			if ((shields[field_0x6c] < strongest && field_0x7c > 10)
				|| (weakest < strongest && shields[field_0x6c] <= weakest))
			{
				field_0x7c = 0;
				if (field_0x60 == 1)
					field_0x64 = field_0x60 = 3;
				else if (field_0x60 == 3)
					field_0x64 = field_0x60 = 1;
			}
		}
	}
	if (field_0x5c != 0 && !useValues)
	{
		if (values[0][field_0x60] < 0.0 && values[0][field_0x64] < 0.0)
			useValues = true;
		if (values[0][field_0x60] >= 0.0)
			field_0x12c[field_0x60] = 0.2f;
		if (values[0][field_0x64] >= 0.0)
			field_0x12c[field_0x64] = 0.2f;
	}
	if (field_0x5c == 0 || useValues)
	{
		if (bestValue < 0.0f)
		{
			memcpy(field_0x12c, values, sizeof(values));
			field_0x35 = false;
			field_0x34 = -1;
		}
		else
		{
			bool ahead = false;
			bool astern = false;
			for (i = 0; i < 1; i++)
			{
				for (int j =0; j < 4; j++)
				{
					if (values[i][j] >= 0.0f)
					{
						if (bestValue > 150.0)
							field_0x12c[j + i * 4] = 1.0f / (values[i][j] - bestValue + 1.0f);
						else
							field_0x12c[j + i * 4] = (bestValue + 1.0f) / (values[i][j] + 1.0f);
					}
					else
					{
						if (j == 2)
							astern = true;
						else if (j == 0)
							ahead = true;
						field_0x12c[j + i * 4] = -1.0f;
					}
				}
			}
			if (astern && ahead)
			{
				if (!field_0x35)
				{
					field_0x35 = true;
					field_0x34 = best;
				}
				field_0x12c[field_0x34 == 1 ? 3 : 1] = -1.0f;
			}
			else
			{
				field_0x35 = false;
				field_0x34 = -1;
			}
		}
	}
	else
	{
		field_0x35 = false;
		field_0x34 = -1;
	}
	if (!aHasTarget)
		ship->vfunction13(targetID);
	field_0x74[1] = field_0x70;
	field_0x74[0] = field_0x6c;
}

// FUNCTION: STARFLEETOP 0x00517db0
void tAIHelmOfficer::fn_00517db0(int aTargetID)
{
	if (field_0x54 != aTargetID && field_0x18 != 3)
	{
		field_0x18 = 1;
		field_0x54 = aTargetID;
		for (int i = 0; i < 4; i++)
			((fn_00514f8b_owner *)&field_0x98_array[i])->fn_00514f8b(
				(const fn_00514f8b_owner *)&tObject_00528a11(field_0x20, 0, i, field_0x54, 0));
		field_0x5c = 0;
		field_0x60 = -1;
		field_0x64 = -1;
		field_0x69 = false;
		field_0x7c = 0;
	}
}

// FUNCTION: STARFLEETOP 0x00517e1a
void tAIHelmOfficer::fn_00517e1a(tPoint3 aPoint)
{
	if (field_0x18 != 3)
	{
		field_0x80 = aPoint;
		field_0x54 = -1;
		field_0x18 = 2;
		for (int i = 0; i < 4; i++)
			((fn_00514f8b_owner *)&field_0x98_array[i])->fn_00514f8b(
				(const fn_00514f8b_owner *)&tObject_00528a11(field_0x20, 0, i, field_0x80, 0));
	}
}

// FUNCTION: STARFLEETOP 0x00517e85
void tAIHelmOfficer::fn_00517e85()
{
	field_0x54 = -1;
	field_0x18 = 3;
	for (int i = 0; i < 4; i++)
		((fn_00514f8b_owner *)&field_0x98_array[i])->fn_00514f8b(
			(const fn_00514f8b_owner *)&tObject_00528a11(field_0x20, 0, i, tPoint3(0.0f, 0.0f, 0.0f), 0));
}

// FUNCTION: STARFLEETOP 0x00517edc
void tAIHelmOfficer::fn_00517edc( tObject_00525081 *aFormation )
{
	field_0x140 = aFormation;
	field_0x18 = aFormation ? 4 : 0;
}
