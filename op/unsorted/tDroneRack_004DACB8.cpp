// Unit:      unsorted/tDroneRack_004DACB8.cpp
// Functions: 0x004dacb8 to 0x004dacb8, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/tDroneRack.h"
#include "unsorted/tObject_0040ce21.h"

int fn_00453c60(const char* param_1, int param_2, int param_3);

// HYPOTHESIS: a global tMatrix at 0x0092ebf8; its name is not known.
// FUNCTION: STARFLEETOP 0x004dac95
// FUNCTION: STARFLEETOP 0x004daca6
tMatrix g_0092ebf8;

// FUNCTION: STARFLEETOP 0x004dacb8
tDroneRack::tDroneRack(int param_1, fn_004e1e99_arg* param_2)
	: tBaseWeapon(param_1)
{
	static tObject_0040ce21 marker("My Cannons to the right of me!");
	fWeaponType = param_2->field_00;
	field_100 = param_2->field_04;
	field_104 = param_2->field_08;
	field_108 = param_2->field_0c;
	vfunction65(0);
	vfunction124(0);
	field_474 = 0;
	field_38 = 1.0f;
	field_4b8 = 4;
	fn_004db0af();
	field_478 = 0;
	float* reload = field_484;
	int count = 4;
	do {
		*reload++ = field_4b4;
	} while (--count);
	field_18 = fn_00453c60("Drone", 31000, 0);
	field_4bc = 1;
	vfunction103();
	vfunction148();
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004dae0d _$E7
