// Unit:      unsorted/tFederationRedicle.cpp
// Functions: 0x004968b2 to 0x00496b97, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tvectormath.h"
#include "unsorted/fn_004966e7_object.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/tWinClockGlobal.h"

// HYPOTHESIS: the members are read from 0x004968b2 only. It calls itself through vtable slot 1,
// reads a float every 12 bytes from +0x14 (taken as the last member of a fn_004966e7_object) and
// a position at +0xbc. The array's length and what lies between the two are guesses.
class tFederationRedicle
{
public:
	virtual void vfunction0();
	virtual void fn_004968b2(tView3D *view, int bar, int part, float from, float to);

	int	field_04;
	int	field_08;
	fn_004966e7_object	field_0c[12];	// where each part of a bar is split
	char	field_9c[0x20];
	tPoint3	field_bc;	// the position on the screen
};

const float g_007a08d8 = 320.0f;
const float g_007a08dc = 4.0f;

extern float g_0084ec50;	// the radius on the screen
extern float g_00917238;
extern float g_009172d8;	// a time in seconds

// Draws a bar of the reticle between two fractions of its height, split at the phases in field_0c.
// FUNCTION: STARFLEETOP 0x004968b2
void tFederationRedicle::fn_004968b2(tView3D *view, int bar, int part, float from, float to)
{
	if (to > from)
	{
		float slide;
		float time = (tWinClockGlobal::Instance()->GetCurrentSystemTimeInSeconds() - g_009172d8) * g_007a08dc;
		if (time < 1.0f)
			slide = (1.0f - time) * g_007a08d8;
		else
			slide = 0.0f;

		bool whole = false;
		float width;
		float x;
		float thick;
		float half;
		switch (bar)
		{
		case 8:
			width = g_00917238 * 0.06f;
			x = g_0084ec50 + slide - width * 2.0f;
			thick = g_00917238 * 0.02f;
			half = thick * 0.5f;
			width = width - half;
			if (part >= 4)
				whole = true;
			break;
		case 4:
			width = g_00917238 * 0.06f;
			thick = g_00917238 * 0.02f;
			half = thick * 0.5f;
			x = width - (g_0084ec50 + slide) + half;
			width = width - half;
			if (part >= 4)
				whole = true;
			break;
		case 2:
			width = g_00917238 * 0.06f;
			thick = g_00917238 * 0.02f;
			half = thick * 0.5f;
			x = g_0084ec50 + slide - width + half;
			width = width - half;
			if (part >= 2)
				whole = true;
			break;
		case 0:
			x = -(g_0084ec50 + slide);
			thick = g_00917238 * 0.02f;
			half = thick * 0.5f;
			width = g_00917238 * 0.06f - half;
			if (part >= 2)
				whole = true;
			break;
		}

		if (whole)
		{
			float gap = g_00917238 * 0.25f;
			float height = g_0084ec50 * 2.0f - thick - gap * 2.0f;
			float y = g_0084ec50 + field_bc.y - gap;
			from = y - half - height * from;
			to = y + half - height * to;
			view->mVtxCoord(x + field_bc.x, from, field_bc.z);
			view->mVtxCoord(x + (width + field_bc.x), from, field_bc.z);
			view->mVtxCoord(x + (width + field_bc.x), to, field_bc.z);
			view->mVtxCoord(x + field_bc.x, to, field_bc.z);
		}
		else if (field_0c[bar + part].m08 > from && field_0c[bar + part].m08 < to)
		{
			fn_004968b2(view, bar, part + 1, from, field_0c[bar + part].m08);
			fn_004968b2(view, bar, part + 1, field_0c[bar + part].m08, to);
		}
		else
			fn_004968b2(view, bar, part + 1, from, to);
	}
}
