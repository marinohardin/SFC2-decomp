// Unit:      unsorted/fn_00628000.cpp
// Functions: 0x00628480 to 0x00628480, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <ctype.h>

// HYPOTHESIS: a case-insensitive comparison of two names, the arguments pointing at the name
// pointers (the shape of a compare callback).
// FUNCTION: STARFLEETOP 0x00628480
int fn_00628480( const unsigned char **first, const unsigned char **second )
{
	const unsigned char *b = *second;
	const unsigned char *a = *first;
	int ca, cb;
	do
	{
		ca = tolower( *a++ );
		cb = tolower( *b++ );
	}
	while ( ca && ca == cb );
	return ca - cb;
}
