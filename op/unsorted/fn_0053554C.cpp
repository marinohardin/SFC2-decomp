#include "unsorted/fn_0053554c_Object.h"
#include <stdlib.h>
#include "Tiger/tvectormath.h"

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global; 0x004bd431 is its destructor wrapper.
// FUNCTION: STARFLEETOP 0x00535529
void fn_00535529()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a matrix that starts as identity; its name is not known.
// FUNCTION: STARFLEETOP 0x0053553a
tMatrix g_00c31f18;












// FUNCTION: STARFLEETOP 0x0053554c
fn_0053554c_Object::fn_0053554c_Object()
{
}
