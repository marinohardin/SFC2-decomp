#include <ctype.h>

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x0040f9de
void fn_0040f9de()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a case-insensitive string comparison.
// FUNCTION: STARFLEETOP 0x0040f9ea
int fn_0040f9ea(char *a, char *b)
{
	int c;
	int d;
	do
	{
		c = tolower((unsigned char)*a++);
		d = tolower((unsigned char)*b++);
	} while (c != 0 && c == d);
	return c - d;
}
