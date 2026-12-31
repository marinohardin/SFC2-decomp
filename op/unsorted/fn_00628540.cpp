// Unit:      unsorted/fn_00628540.cpp
// Functions: 0x00628540 to 0x00628540, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <ctype.h>

#include "Tiger/tZipInfoMgr.h"

// HYPOTHESIS: a comparison for a sorted table of names: the key against the name the element
// points to, ignoring case.
// FUNCTION: STARFLEETOP 0x00628540
int fn_00628540( const char *a, const char **b )
{
	const char *p = *b;
	int c1;
	int c2;
	do
	{
		c1 = tolower( (unsigned char)*a++ );
		c2 = tolower( (unsigned char)*p++ );
	}
	while ( c1 != 0 && c1 == c2 );
	return c1 - c2;
}

// FUNCTION: STARFLEETOP 0x00628580
tZipInfoMgr::tZipEntry::~tZipEntry()
{
	if ( field_0 )
		delete field_0;
}
