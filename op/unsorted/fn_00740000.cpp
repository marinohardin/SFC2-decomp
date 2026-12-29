// Unit:      unsorted/fn_00740000.cpp
// Functions: 0x00740005 to 0x00740d92, 47 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <windows.h>
#include <errno.h>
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


struct fn_00740ba8_File
{
	HANDLE field_00;
	unsigned char field_04;
	char field_05;
	int field_08;
	CRITICAL_SECTION field_0c;
};

extern fn_00740ba8_File* g_00c81a20[];
extern int g_00c81b20;

unsigned long* fn_00737762();
void fn_00746cc2( int fd );
void fn_00746d21( int fd );
int fn_007409cf( int fd, void* buffer, unsigned int count );


extern double g_0088f3d0;
extern double g_0088f3d8;
extern double g_0088f3f0;
int fn_00740357( double value );

// FUNCTION: STARFLEETOP 0x00740227
int fn_00740227( double base, double exponent, double* result )
{
	volatile double magnitude = base < 0.0 ? -base : base;
	int error = 0;
	if ( ( (unsigned long*)&exponent )[1] == 0x7ff00000 && !( (unsigned long*)&exponent )[0] )
	{
		if ( magnitude > 1.0 )
			goto positive;
		else if ( magnitude < 1.0 )
			goto zero;
		else
		{
			*result = g_0088f3d8;
			error = 1;
		}
	}
	else if ( ( (unsigned long*)&exponent )[1] == 0xfff00000 && !( (unsigned long*)&exponent )[0] )
	{
		if ( magnitude > 1.0 )
			goto zero;
		else if ( magnitude < 1.0 )
			goto positive;
		else
		{
			*result = g_0088f3d8;
			error = 1;
		}
	}
	else if ( ( (unsigned long*)&base )[1] == 0x7ff00000 && !( (unsigned long*)&base )[0] )
	{
		if ( exponent > 0.0 )
		{
positive:
			*result = g_0088f3d0;
		}
		else if ( exponent < 0.0 )
		{
zero:
			*result = 0.0;
		}
		else
			*result = 1.0;
	}
	else if ( ( (unsigned long*)&base )[1] == 0xfff00000 && !( (unsigned long*)&base )[0] )
	{
		int parity = fn_00740357( exponent );
		if ( exponent > 0.0 )
			*result = parity == 1 ? -g_0088f3d0 : g_0088f3d0;
		else if ( exponent < 0.0 )
			*result = parity == 1 ? g_0088f3f0 : 0.0;
		else
			*result = 1.0;
	}
	return error;
}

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

// FUNCTION: STARFLEETOP 0x0074096a
int fn_0074096a( int fd, void* buffer, unsigned int count )
{
	if ( (unsigned int)fd < (unsigned int)g_00c81b20 &&
		( g_00c81a20[fd >> 5][fd & 31].field_04 & 1 ) )
	{
		fn_00746cc2( fd );
		int result = fn_007409cf( fd, buffer, count );
		fn_00746d21( fd );
		return result;
	}
	errno = EBADF;
	*fn_00737762() = 0;
	return -1;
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
