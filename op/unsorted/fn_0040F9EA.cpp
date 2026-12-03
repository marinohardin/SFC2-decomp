#include <ctype.h>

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
