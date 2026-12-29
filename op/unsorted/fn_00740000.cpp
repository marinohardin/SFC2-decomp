// Unit:      unsorted/fn_00740000.cpp
// Functions: 0x00740005 to 0x00740d92, 47 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stddef.h>



extern int g_00c800b8;
void fn_0073b130( int lock );
void fn_0073b191( int lock );
void fn_00740d92();


extern unsigned short* g_0088ebd4;
int fn_00749bdd( unsigned long kind, const wchar_t* text, int count, unsigned short* out, int page, int locale );


int fn_00749b4b( double value );
double fn_00740005( double value );
extern const double g_0079e100;

// FUNCTION: STARFLEETOP 0x00740357
int fn_00740357( volatile double value )
{
	if ( !( fn_00749b4b( value ) & 0x90 ) )
	{
		volatile double rounded = fn_00740005( value );
		if ( rounded == value )
		{
			value /= g_0079e100;
			return fn_00740005( value ) == value ? 2 : 1;
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x007405c5
unsigned int fn_007405c5( const wchar_t* text, unsigned int limit )
{
	const wchar_t* end = text;
	unsigned int left = limit;
	while ( left-- && *end )
		++end;
	if ( !*end )
		return end - text;
	return limit;
}

// FUNCTION: STARFLEETOP 0x007405f5
int fn_007405f5( wchar_t ch, unsigned short mask )
{
	unsigned short flags;
	if ( ch == 0xffff )
		return 0;
	if ( ch < 256 )
		flags = g_0088ebd4[ch];
	else if ( !fn_00749bdd( 1, &ch, 1, &flags, 0, 0 ) )
		return 0;
	return flags & mask;
}

// FUNCTION: STARFLEETOP 0x00740d64
void fn_00740d64()
{
	if ( !g_00c800b8 )
	{
		fn_0073b130( 11 );
		if ( !g_00c800b8 )
		{
			fn_00740d92();
			++g_00c800b8;
		}
		fn_0073b191( 11 );
	}
}
