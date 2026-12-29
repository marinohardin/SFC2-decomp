// Unit:      unsorted/fn_0074B000.cpp
// Functions: 0x0074b0aa to 0x0074bfb3, 34 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// FUNCTION: STARFLEETOP 0x0074b0aa
void fn_0074b0aa( const char* src, char** out, unsigned int* left )
{
	while ( *left && *src )
	{
		*(*out)++ = *src++;
		--*left;
	}
}
