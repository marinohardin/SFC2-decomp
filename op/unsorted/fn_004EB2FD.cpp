//	fn_004EB2FD.cpp: tTRBeam's constructor (original file unknown).
#define tvectormath_destructor	// MATCH-ONLY: the global matrix registers an empty destructor at exit
#include "Tiger/tvectormath.h"
#include "unsorted/tTRBeam.h"
#include "unsorted/fn_0040ce21_type.h"

int fn_00453c60(const char* param_1, int param_2, int param_3);

// The class declares no destructor: the compiler's, a jump to tBaseWeapon's at 0x004d8da6.
// FUNCTION: STARFLEETOP 0x004d8da6 ??1tTRBeam@@UAE@XZ

// HYPOTHESIS: a global matrix at 0x0092f230; its name is not known. Its empty destructor is the lone
// `ret` at 0x004bd431.
// FUNCTION: STARFLEETOP 0x004eb2da
// FUNCTION: STARFLEETOP 0x004eb2eb
tMatrix g_0092f230;

// FUNCTION: STARFLEETOP 0x004eb2fd
tTRBeam::tTRBeam(int param_1, fn_004e1e99_arg* param_2)
	: tBaseWeapon(param_1)
{
	static fn_0040ce21_type marker("badda bing badda bang");
	fWeaponType = param_2->field_00;
	field_100 = param_2->field_04;
	field_104 = param_2->field_08;
	field_108 = param_2->field_0c;
	vfunction65(0);
	vfunction124(0);
	// The original looks up "PhaserA" here, not a name of its own.
	field_18 = fn_00453c60("PhaserA", 39067, 0);
	vfunction148();
	field_38 = 4.0f;
	field_110 = 13;
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004eb3c6 _$E7

// FUNCTION: STARFLEETOP 0x004eb3c7 ??_GtTRBeam@@UAEPAXI@Z
