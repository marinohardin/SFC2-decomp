#include "unsorted/fn_004881a9_Object.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00488195 is not defined in a unit yet.
void fn_00488195();

// FUNCTION: STARFLEETOP 0x00488189
void fn_00488189()
{
	atexit(fn_00488195);
}








// FUNCTION: STARFLEETOP 0x004881a9
bool fn_004881a9_Object::fn_004881a9(const fn_004881a9_Object& other) const
{
    return field_4 < other.field_4;
}
