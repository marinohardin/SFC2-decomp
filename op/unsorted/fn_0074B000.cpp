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

// FUNCTION: STARFLEETOP 0x0074b140
void fn_0074b140( int value, char** out, unsigned int* left )
{
	char* end = *out;
	do
	{
		if ( *left <= 1 )
			break;
		*end++ = (char)( value % 10 + '0' );
		--*left;
	} while ( ( value /= 10 ) > 0 );

	char* start = *out;
	*out = end--;
	do
	{
		char ch = *end;
		*end-- = *start;
		*start++ = ch;
	} while ( start < end );
}
