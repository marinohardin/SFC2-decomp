#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the type of the object at 0x00798618 is unknown; only its address is used here.
extern char g_00798618[];

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x004307b9
void fn_004307b9()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x004307c5
char* fn_004307c5()
{
	return g_00798618;
}

// HYPOTHESIS: the exit registration of another global object with an empty destructor, as above.
// FUNCTION: STARFLEETOP 0x004307e0
void fn_004307e0()
{
	atexit( fn_004bd431 );
}
