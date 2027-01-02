#include "unsorted/tEntityShip.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tNetMsg_kMoveInDirection.h"
#include "unsorted/tNetMsg_kMoveTo.h"
#include "unsorted/tNetMsg_kOrbit.h"
#include "unsorted/tNetMsg_kHoldPosition.h"

class tShipSystems;
tShipSystems* fn_00448e4b( unsigned long param_1, int param_2 );

// HYPOTHESIS: two double globals holding times.
extern double g_0090bef0;
extern double g_00c7c148;
// HYPOTHESIS: a flag the first ship sets; no other use of it is known.
extern bool g_008e0db4;

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x004145aa
void fn_004145aa()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global matrix at 0x008e0d70; its name is not known.
// FUNCTION: STARFLEETOP 0x004145bb
tMatrix g_008e0d70;

// FUNCTION: STARFLEETOP 0x004146a7
tEntityShip::tEntityShip()
{
	field_a90 = 0.15f;
	field_a88 = -1.0f;
	static tObject_0040ce21 marker("Ship Sighted");
	field_0x88 = 0;
	field_1bc = 0;
	fClassification |= 2;
	// HYPOTHESIS: the header's class for the object at 0xad4 is a view of tShipSystems.
	field_ad4 = (tObject_00416d41_ad4 *)fn_00448e4b((unsigned long)this, 0);
	field_86c = -2;
	field_870 = -1;
	field_874 = -1;
	field_87d[0] = 0;
	field_a0c = false;
	fProperties |= 0x13;
	field_a08 = 0;
	field_87c = false;
	field_0x90 = 0;
	field_0x92 = 0;
	field_0x94 = 0;
	field_8a0 = 0.0f;
	field_8a4 = 0.0f;
	field_8a8 = 0.0f;
	field_8ac = 0.0f;
	field_8b0 = 0.0f;
	field_8b4 = 10.0f;
	field_8b8 = 0.0f;
	field_8bc = 0.0f;
	field_8c0 = 0.0f;
	field_8c8 = 0.0f;
	field_8c4 = 0.0f;
	field_8cc.mSet(0.0f, 0.0f, 0.0f);
	field_8d8.mSet(0.0f, 0.0f, 0.0f);
	field_90c.mSet(0.0f, 0.0f, 0.0f);
	field_928 = 0;
	field_8e4 = 120.0f;
	field_934 = -1;
	field_944 = 0;
	field_0x17c = 0.0f;
	field_938 = 0;
	field_8e8.mSet(0.0f, 0.0f, 0.0f);
	field_8f4.mSet(0.0f, 0.0f, 0.0f);
	field_900.mSet(0.0f, 0.0f, 0.0f);
	field_92a = 0;
	field_92c = 0;
	field_92e = 0;
	float now = g_0090bef0;
	field_940 = 4.0f;
	field_930 = now;
	field_a28[0] = 0.0f;
	field_a28[1] = 0.0f;
	field_a28[2] = 0.0f;
	field_a34[0] = 0.0f;
	field_a34[1] = 0.0f;
	field_a34[2] = 0.0f;
	field_948[0] = 0.0f;
	field_948[1] = 0.0f;
	field_948[2] = 0.0f;
	field_948[3] = 0.0f;
	field_948[4] = 0.0f;
	field_948[5] = 0.0f;
	field_948[6] = 0.0f;
	field_948[7] = 0.0f;
	field_948[8] = 0.0f;
	field_948[9] = 0.0f;
	field_948[10] = 0.0f;
	field_948[11] = 0.0f;
	field_0x198.mSet(0.0f, 0.0f, 0.0f);
	field_a44 = new fn_004288d1_Object(this);
	field_980.mIdentity();
	field_0xe6.mSet(0.0f, 0.0f, 0.0f);
	if (!g_008e0db4)
		g_008e0db4 = true;
	int i;
	for (i = 0; i < 10; i++)
		field_a54[i] = 0;
	for (i = 1; i <= 4; i++)
		fn_00414b47(i);
	field_a94 = -1;
	field_a7c = 0.0f;
	field_a8c = 0;
	field_a80 = 0.0f;
	field_a84 = 0.0f;
	for (i = 0; i < 5; i++)
		field_a98[i] = g_00c7c148;
	field_a10 = -1;
	field_a18 = new tNetMsg_kMoveInDirection;
	field_a1c = new tNetMsg_kMoveTo;
	field_a20 = new tNetMsg_kOrbit;
	field_a24 = new tNetMsg_kHoldPosition;
	field_a14 = true;
	field_ac0 = 0.0;
	field_ad9 = false;
	field_ada = false;
	field_adb = false;
	field_adc = false;
	field_ad8 = true;
	field_add = true;
	field_af0 = false;
	field_af4 = 0;
	for (i = 0; i < 4; i++)
	{
		field_afc[i] = 0.0f;
		field_af8[i] = false;
	}
	field_b0c = 0.4f;
}

// FUNCTION: STARFLEETOP 0x00414b2a
int tEntityShip::vfunction70()
{
	return field_878;
}

// FUNCTION: STARFLEETOP 0x00414b31
float tEntityShip::vfunction64()
{
	return field_ac8;
}

// FUNCTION: STARFLEETOP 0x00414b38
float tEntityShip::vfunction65()
{
	return field_8a8;
}

// FUNCTION: STARFLEETOP 0x00414b3f
short tEntityShip::vfunction75()
{
	return field_92e;
}

// FUNCTION: STARFLEETOP 0x00414b47
void tEntityShip::fn_00414b47(int param_1)
{
	// HYPOTHESIS: a 100-byte record cleared on allocation; its class is not known.
	int *record = (int *)operator new(100);
	if (record != 0)
	{
		for (int i = 0; i < 25; i++)
			record[i] = 0;
	}
	else
		record = 0;
	field_a54[param_1] = record;
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00414b8e _$E18
