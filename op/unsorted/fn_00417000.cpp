// Unit:      unsorted/fn_00417000.cpp
// Functions: 0x00417582 to 0x00417ee8, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tEntity_Mine.h"
#include "unsorted/tEntity_Transporter.h"
#include "unsorted/tObject_0040ce21.h"
#include "Source/shipsys/tractor.h"
#include "unsorted/tScrollText_Base.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/fn_004255b5_class.h"

extern tEntityMgr g_008e1060;
extern tObject_00455897 *g_0090be5c;	// the tractor clumps
extern fn_004255b5_class gObject_008f5170;
extern tScrollText_Base *g_0096908c;
extern const char g_00796e90[];
extern float g_00795bf0;

// HYPOTHESIS: turns three angles by the ship's rates (30 steps to the unit of time), up to their
// targets. The first block stores its target in the second value, as the original does.
// FUNCTION: STARFLEETOP 0x00417582
void tEntityShip::fn_00417582(short *param_1, short *param_2, short *param_3, float param_4)
{
	if (field_948[0] != field_948[1])
	{
		float delta = param_4 * field_948[6] * 30.0f;
		if (field_948[6] >= 0.0f && delta + field_948[0] > field_948[1])
		{
			delta = field_948[1] - field_948[0];
			field_948[2] = field_948[1];
		}
		else if (field_948[6] < 0.0f && delta + field_948[0] < field_948[1])
		{
			delta = field_948[1] + field_948[0];
			field_948[0] = field_948[1];
		}
		else
			field_948[0] += delta;
		*param_1 += delta;
	}
	if (field_948[2] != field_948[3])
	{
		float delta = param_4 * field_948[7] * 30.0f;
		if (field_948[7] >= 0.0f && delta + field_948[2] >= field_948[3])
		{
			delta = field_948[3] - field_948[2];
			field_948[2] = field_948[3];
		}
		else if (field_948[7] < 0.0f && delta + field_948[2] <= field_948[3])
		{
			delta = field_948[3] + field_948[2];
			field_948[2] = field_948[3];
		}
		else
			field_948[2] += delta;
		*param_2 += delta;
	}
	if (field_948[4] != field_948[5])
	{
		float delta = param_4 * field_948[8] * 30.0f;
		if (field_948[8] >= 0.0f && delta + field_948[4] > field_948[5])
		{
			delta = field_948[5] - field_948[4];
			field_948[4] = field_948[5];
		}
		else if (field_948[8] < 0.0f && delta + field_948[4] < field_948[5])
		{
			delta = field_948[5] + field_948[4];
			field_948[4] = field_948[5];
		}
		else
			field_948[4] += delta;
		*param_3 += delta;
	}
}

extern "C" double fn_00737fa4(double);	// HYPOTHESIS: the C library's cos

// HYPOTHESIS: an inline conversion of degrees to the 65536 units of a turn; the statics below are
// filled at run time with folded constants, as an inline call's result is.
inline short fn_inline_degrees(float aDegrees)
{
	float turns = aDegrees / 360.0f;
	return (short)(turns * 65536.0f);
}

// HYPOTHESIS: wobbles the ship: three phases in degrees advance by the rates given, the strength
// of each axis moves towards its target, and the angles are the cosines times one degree or less
// (65536 to the turn).
// HYPOTHESIS: not exact: in the last two products the original multiplies by the strength and the
// scale in the other order. The compiler picks that order itself; the source's does not change it.
// FUNCTION: STARFLEETOP 0x004177cb
void tEntityShip::fn_004177cb(float param_1, float param_2, float param_3, float param_4)
{
	static short maxX = fn_inline_degrees(1.0f);
	static short maxY = maxX;
	static short maxZ = fn_inline_degrees(0.625f);

	fn_owner_slot79_result *helm = (fn_owner_slot79_result *)field_ad4->vfunction79();
	if (helm)
	{
		if (helm->fn_0043c019() && field_a28[0] < 0.99f)
		{
			field_a28[0] = 1.0f;
			field_a28[1] = 1.0f;
			field_a28[2] = 1.0f;
		}
		else if (!helm->fn_0043c019() && field_a28[0] > 0.99f)
		{
			field_a28[0] = 0.0f;
			field_a28[1] = 0.0f;
			field_a28[2] = 0.0f;
		}
	}

	field_948[9] += param_1 * param_4;
	field_948[10] += param_2 * param_4;
	field_948[11] += param_3 * param_4;
	if (field_948[9] > 360.0f)
		field_948[9] -= 360.0f;
	if (field_948[10] > 360.0f)
		field_948[10] -= 360.0f;
	if (field_948[11] > 360.0f)
		field_948[11] -= 360.0f;

	if (field_a28[0] > field_a34[0])
	{
		field_a34[0] += param_4 * 15.0f;
		if (field_a34[0] > field_a28[0])
			field_a34[0] = field_a28[0];
	}
	else if (field_a28[0] < field_a34[0])
	{
		field_a34[0] -= param_4 * 15.0f;
		if (0.0f > field_a34[0])
			field_a34[0] = 0.0f;
	}
	if (field_a28[1] > field_a34[1])
	{
		field_a34[1] += param_4 * 15.0f;
		if (field_a34[1] > field_a28[1])
			field_a34[1] = field_a28[1];
	}
	else if (field_a28[1] < field_a34[1])
	{
		field_a34[1] -= param_4 * 15.0f;
		if (0.0f > field_a34[1])
			field_a34[1] = 0.0f;
	}
	if (field_a28[2] > field_a34[2])
	{
		field_a34[2] += param_4 * 15.0f;
		if (field_a34[2] > field_a28[2])
			field_a34[2] = field_a28[2];
	}
	else if (field_a28[2] < field_a34[2])
	{
		field_a34[2] -= param_4 * 15.0f;
		if (0.0f > field_a34[2])
			field_a34[2] = 0.0f;
	}

	float x, y, z;
	y = field_948[10] * 0.01745328f;
	z = field_948[11] * 0.01745328f;
	x = field_948[9] * 0.01745328f;
	field_92a = (short)(fn_00737fa4(x) * maxX * field_a34[0]);
	field_92c = (short)(fn_00737fa4(y) * maxY * field_a34[1]);
	field_92e = (short)(fn_00737fa4(z) * maxZ * field_a34[2]);
}

// FUNCTION: STARFLEETOP 0x00417b2a
void tEntityShip::vfunction72(tPoint3 *param_1, float param_2)
{
	tObject_0045565f *item = g_0090be5c->fn_00455a40(field_0x194);
	if (item)
		*param_1 = item->field_0x10;
}

// HYPOTHESIS: runs down the time the ship has left after its death, or moves the ship by its own
// speed (or its tractor clump's) and the push at 0x198, and keeps the speed it made.
// FUNCTION: STARFLEETOP 0x00417bc6
void tEntityShip::vfunction6(float aValue)
{
	if (field_a8c && (field_a90 -= aValue) < 0.0f)
	{
		fn_004165b7();
		return;
	}
	if (aValue > 0.0f)
	{
		tPoint3 move;
		if (field_0x194 == -1)
			vfunction73(&move, aValue);
		else
			vfunction72(&move, aValue);
		tPoint3 position = fCurrPos;
		move = move + field_0x198;
		field_0x198.mSet(0.0f, 0.0f, 0.0f);
		if (vfunction59() >= 0 && vfunction63() >= 4.01f * 10.0)
		{
			int id = fID;
			if (((tObject_00525081 *)&g_008e1060)->fn_00525081() == id)
				g_0096908c->vfunction5("WeaselWarning", 1, (long)g_00796e90, g_00795bf0);
			vfunction61();
		}
		field_ac8 = (int)(move.mLength() / aValue * 100.0f) * 0.01f;
		position = position + move;
		fn_00417d3f(position);
		gObject_008f5170.fn_004257b4(this);
	}
}

// HYPOTHESIS: keeps the current position as the last one and moves the entity to the point.
// FUNCTION: STARFLEETOP 0x00417d3f
void tEntity::fn_00417d3f(const tPoint3 &aPoint)
{
	fLastPos = fCurrPos;
	fCurrPos = aPoint;
}

// FUNCTION: STARFLEETOP 0x00417d69
void tEntityShip::fn_00417d69(tPoint3 aPoint, tID aMineID, int aType, bool aTransport)
{
	if (aTransport)
	{
		tEntity_Transporter *transporter = new tEntity_Transporter(fn_00754a9b(), aPoint);
		if (transporter)
		{
			static tObject_0040ce21 marker("Transporting Mine!");
			transporter->fID = g_008e1060.mGetNextPlayerID();
			transporter->fn_0041089e(&fCurrPos);
			tID id = fID;	// HYPOTHESIS: a local; the original loads the ID before the call's vftable
			g_0084b47c->vfunction7(0x34, id);
			g_008e1060.mAddEntity(transporter);
		}
	}
	tEntity_Mine *mine = new tEntity_Mine;
	if (mine)
	{
		static tObject_0040ce21 marker("Mining!");
		mine->fID = aMineID;
		mine->fn_0041089e(&aPoint);
		mine->fn_00412981(fID);
		mine->fn_00412999(aType);
		mine->fn_004129e2();
		g_0084b47c->vfunction7(0x30, fID);
		g_008e1060.mAddEntity(mine);
		fn_00419e4a(6);
	}
}
