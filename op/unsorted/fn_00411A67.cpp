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
