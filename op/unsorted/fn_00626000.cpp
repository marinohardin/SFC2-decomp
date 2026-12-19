// Placeholder written by tools/units.py. Delete this block when the unit's first
// function lands; the generator never touches a file with content.
// Unit:      unsorted/fn_00626000.cpp
// Functions: 0x00626240 to 0x00626240, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// FUNCTION: STARFLEETOP 0x00626240
int StrLen( const char *s )
{
	int n = 0;
	if( s )
		while( s[n] )
			n++;
	return n;
}
