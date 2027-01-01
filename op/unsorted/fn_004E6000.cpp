#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tPhaserXBank.h"

// HYPOTHESIS: the function is taken as tPhaserXBank's: it orders the floats at +0x470 by the
// count its slot 9 returns. No caller shows the class.
// FUNCTION: STARFLEETOP 0x004e6461
void tPhaserXBank::fn_004e6461()
{
	for (int i = vfunction10() - 1; i > 0; i--)
	{
		if (field_470[i] < field_470[i - 1])
			fn_004d871f(&field_470[i], &field_470[i - 1]);
	}
}

// FUNCTION: STARFLEETOP 0x004e64b8
// FUNCTION: STARFLEETOP 0x004e64ac
// FUNCTION: STARFLEETOP 0x004e64a2
tPhX_Creator g_PhX_Creator;
