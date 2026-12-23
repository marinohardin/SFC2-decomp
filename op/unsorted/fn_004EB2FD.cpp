//	fn_004EB2FD.cpp: tTRBeam's constructor (original file unknown).
#include "unsorted/tTRBeam.h"
#include "unsorted/fn_0040ce21_type.h"

int fn_00453c60(const char* param_1, int param_2, int param_3);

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
