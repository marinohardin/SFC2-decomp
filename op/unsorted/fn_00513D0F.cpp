#include "unsorted/tAIWeaponOfficer.h"

#include "unsorted/g_0096d858_Owner.h"

// HYPOTHESIS: a global at 0x0096e188; its name is not known.
// FUNCTION: STARFLEETOP 0x00513cec
// FUNCTION: STARFLEETOP 0x00513cfd
g_0096d858_Owner g_0096e188;

// FUNCTION: STARFLEETOP 0x00513d0f
tObject_00513d0f::tObject_00513d0f()
{
	fn_00513d1b();
}

// FUNCTION: STARFLEETOP 0x00513d1b
void tObject_00513d0f::fn_00513d1b()
{
    field_0x0 = 0.0f;
    for (int i = 0; i < 15; i++) {
        field_0x4[i] = 0;
        field_0x13[i] = (char)0xff;
        field_0x24[i] = 0.0f;
    }
}

// FUNCTION: STARFLEETOP 0x00513d44
tObject_00513d44::tObject_00513d44()
{
	field_0x0 = 0;
	field_0x1 = 0;
	field_0x4 = 0.0f;
	field_0xc = 0xff;
	field_0x8 = 0.0f;
}

// HYPOTHESIS: parameter types guessed from the stores.
// FUNCTION: STARFLEETOP 0x00513d5c
tObject_00513d44::tObject_00513d44(char param_1, float param_2, float param_3, int8u param_4, char param_5)
{
	field_0x0 = param_5;
	field_0x1 = param_1;
	field_0x4 = param_2;
	field_0x8 = param_3;
	field_0xc = param_4;
}
