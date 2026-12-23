// Unit:      unsorted/fn_00411A67.cpp
// Functions: 0x00411a67 to 0x00411cf3, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tEntity_Astral_Edge_O_Space.h"
#include "unsorted/tEntityMgr.h"

extern tEntityMgr g_008e1060;

// HYPOTHESIS: the empty body at 0x005d80e0, which the linker shares among many functions. The
// original calls it here as a member function, with the object in ecx and nothing pushed; it is
// declared as the symbol table has it.
void fn_005d80e0(void *);

// FUNCTION: STARFLEETOP 0x00411a72
void tEntity_Astral_Edge_O_Space::vfunction67(tEntity_Astral *aOther)
{
	if (aOther == g_008e1060.mGetPlayersControledEntity())
	{
		tPoint3 pos = aOther->fCurrPos;
		field_0x1bc = 0;
		float left = pos.x - g_008e08a8.x;
		if (left < 0.0f)
			left = -left;
		if (left < 200.0f)
			field_0x1bc |= 4;
		float right = pos.x - g_008e08b8.x;
		if (right < 0.0f)
			right = -right;
		if (right < 200.0f)
			field_0x1bc |= 8;
		float nearX = left < right ? left : right;
		float top = pos.y - g_008e08a8.y;
		if (top < 0.0f)
			top = -top;
		if (top < 200.0f)
			field_0x1bc |= 2;
		float bottom = pos.y - g_008e08b8.y;
		if (bottom < 0.0f)
			bottom = -bottom;
		if (bottom < 200.0f)
			field_0x1bc |= 1;
		float nearY = top < bottom ? top : bottom;
		float nearest = nearY < nearX ? nearY : nearX;
		field_0x1bd = 0;
		if (nearest < 200.0f)
			field_0x1bd = 1;
		if (nearest < 100.0f)
		{
			field_0x1bd = 2;
			fn_005d80e0(this);
		}
		if (nearest < 50.0f)
			field_0x1bd = 3;
	}
}

// FUNCTION: STARFLEETOP 0x00411bda
void tEntity_Astral_Edge_O_Space::vfunction4(tObject_00413ac3_arg *aObject)
{
	if (field_0x1be == 0)
	{
		if (g_008e090c != 0)
		{
			if (g_008e0910 != 0 && field_0x1bd > 0)
			{
				tPoint3 corner1;
				tPoint3 corner2;
				corner1.z = 0.0f;
				corner1.x = g_008e08a8.x;
				corner1.y = g_008e08b8.y;
				corner2.z = 0.0f;
				corner2.x = g_008e08b8.x;
				corner2.y = g_008e08a8.y;
				if (field_0x1bc & 1)
					fn_00411cf3(aObject, &corner1, &g_008e08b8);
				if (field_0x1bc & 8)
					fn_00411cf3(aObject, &corner2, &g_008e08b8);
				if (field_0x1bc & 4)
					fn_00411cf3(aObject, &corner1, &g_008e08a8);
				if (field_0x1bc & 2)
					fn_00411cf3(aObject, &corner2, &g_008e08a8);
			}
		}
		else
		{
			g_008e090c = this;
			g_008e08b8 = fCurrPos;
		}
	}
	else if (g_008e0910 == 0)
	{
		g_008e0910 = this;
		g_008e08a8 = fCurrPos;
	}
}
