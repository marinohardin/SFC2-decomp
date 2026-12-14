// Unit:      unsorted/fn_004DC200.cpp
// Functions: 0x004dc200 to 0x004dc7da, 15 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

// The symbol table gives no class. The object arrives in ecx and has four floats at +0x490 and
// four integers at +0x4a0.
// HYPOTHESIS: a non-virtual tESG2 method (it lies among tESG2's virtuals; tESG2 is 0x508 bytes).
// The members are tESG2's (unsorted/tESG2.h).

#include "unsorted/tESG2.h"
#include "unsorted/tEntity.h"
#include "unsorted/tAntiDroneRack.h"
#include "unsorted/fn_0040ce21_type.h"

extern tEntity *g_008e1090[];

// HYPOTHESIS: the integers at +0x470 are entity IDs, -1 when empty. Slot 17 of the entity
// returns its kind and slot 4 removes it.

// HYPOTHESIS: one float for each of the four values slot 151 returns.
extern float g_008562f4[];

// HYPOTHESIS: the ship slot 33 returns is an entity; its slot 14 returns a float.
// FUNCTION: STARFLEETOP 0x004dc200
float tESG2::vfunction155()
{
	tEntity *ship = (tEntity *)vfunction33();
	if (ship != 0)
	{
		return ship->vfunction14() + g_008562f4[vfunction151()];
	}
	return g_008562f4[vfunction151()];
}

// FUNCTION: STARFLEETOP 0x004dc23e
float tESG2::vfunction154()
{
	return g_008562f4[vfunction151()];
}

// FUNCTION: STARFLEETOP 0x004dc24e
void tESG2::fn_004dc24e(int aIndex)
{

	if (field_470[aIndex] >= 0)
	{
		tEntity *entity = (field_470[aIndex] < 0 || field_470[aIndex] >= 0x4000) ? 0 : g_008e1090[field_470[aIndex]];
		if (entity && entity->vfunction18() == 0xb)
		{
			entity->vfunction5();
			field_470[aIndex] = -1;
		}
	}
}

// FUNCTION: STARFLEETOP 0x004dc297
tESG2::tESG2(int param_1, fn_004e1e99_arg* param_2)
	: tBaseWeapon(param_1)
{
	static fn_0040ce21_type marker("Extra Special Guy!");
	field_f8 = param_2->field_00;
	field_100 = param_2->field_04;
	field_104 = param_2->field_08;
	field_108 = param_2->field_0c;
	for (int i = 0; i < 4; i++)
	{
		field_480[i] = 0.0f;
		field_490[i] = 0.0f;
		field_4d0[i] = 0.0f;
		field_4b0[i] = 0;
		field_4a0[i] = 0;
		field_470[i] = -1;
	}
	field_4c8 = 0;
	field_4c0 = 0;
	field_4cc = 0;
	fn_004dc62d();
	tESG2::vfunction148();
	field_4f1 = 0;
	field_4e8 = 0.0;
	field_4f0 = 0;
	field_4e0 = 0.0f;
}

// FUNCTION: STARFLEETOP 0x004dc382
// FUNCTION: STARFLEETOP 0x004dc39e
tESG2::~tESG2()
{
	for (int i = 0; i < 4; i++)
	{
		fn_004dc24e(i);
	}
}

// HYPOTHESIS: the ESG weapon's counterpart of tPhaserBank's 0x004e20f4; the integer at +0x4c4
// is one more than field_104.

// FUNCTION: STARFLEETOP 0x004dc479
void tESG2::vfunction63()
{
	field_45 = 0;
}

// FUNCTION: STARFLEETOP 0x004dc62d
void tESG2::fn_004dc62d()
{
	vfunction65(0);
	fn_004e20d1("ESG", 0xc60c);
	field_4c4 = field_104 + 1;
	vfunction57(field_4c4 * 128);
	vfunction55(field_4c4 * 128);
	vfunction67(5.0f);
	vfunction69(field_4c4 * 5.0f);
	field_2c->vfunction132();
}

// FUNCTION: STARFLEETOP 0x004dc6b5
void tESG2::vfunction105(int param_1)
{
	tBaseWeapon::vfunction105(param_1);
	fn_004dc62d();
}

// FUNCTION: STARFLEETOP 0x004dc734
void tESG2::fn_004dc734()
{

    for (int i = 0; i < 4; i++)
    {
        if (field_490[i] != 0.0f)
        {
            field_4a0[i] = 0;
            field_490[i] = 0.0f;
        }
    }
}

// HYPOTHESIS: tESG2's slot 142 holds this body too (the linker folded the two).
// FUNCTION: STARFLEETOP 0x004dc7da
float tAntiDroneRack::vfunction142(char, unsigned char)
{
	return 0.0f;
}
