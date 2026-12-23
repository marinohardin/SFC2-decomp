#include "unsorted/tAIWeaponOfficer.h"

// HYPOTHESIS: the owning class is unknown; the object arrives in ecx.
struct fn_00513d1b_Layout {
    float m00;
    char m04[15];
    char m13[15];
    float m24[15];
    void fn_00513d1b();
};

// FUNCTION: STARFLEETOP 0x00513d1b
void fn_00513d1b_Layout::fn_00513d1b()
{
    m00 = 0.0f;
    for (int i = 0; i < 15; i++) {
        m04[i] = 0;
        m13[i] = (char)0xff;
        m24[i] = 0.0f;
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
