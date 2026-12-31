// Unit:      unsorted/fn_00740000.cpp
// Functions: 0x00740005 to 0x00740d92, 47 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <windows.h>
#include <errno.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

extern int g_00c800b8;
void fn_0073b130( int lock );
void fn_0073b191( int lock );
void fn_00740d92();

extern unsigned short* g_0088ebd4;
int fn_00749bdd( unsigned long kind, const wchar_t* text, int count, unsigned short* out, int page, int locale );

int fn_00749b4b( double value );
extern "C" double __cdecl _frnd( double value );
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

extern "C" void __cdecl _amsg_exit( int code );

void fn_007376e6( unsigned long error );
long fn_0073c826( int fd, long offset, int origin );

extern int g_0088f688;
extern int g_0088f678;
extern int g_00c80000;
extern TIME_ZONE_INFORMATION g_00c80008;
extern long g_0088f5e4;
extern int g_0088f5e8;
extern long g_0088f5ec;
extern unsigned int g_00c7ffec;
extern char* g_0088f670[2];
extern char* g_00c800b4;
char* fn_00749da2( const char* name );
void fn_007364c0( char* dst, const char* src );
long fn_0073641f( const char* text );

#include <malloc.h>

extern int g_00c7fffc;
extern char g_0090e434[];
unsigned int fn_007405c5( const wchar_t* text, unsigned int limit );

// MATCH-ONLY: the volatile accesses keep the original's stores and loads of each double. exponent is
// also reached as ( &base )[1], the next argument on the stack: under one name for both, the compiler
// joins a store and the load after it into one fst.
// FUNCTION: STARFLEETOP 0x00740227
int fn_00740227( double base, double exponent, double* result )
{
	int error = 0;
	volatile double magnitude = base < 0.0 ? -base : *(volatile double*)&base;
	if ( ( (unsigned long*)&exponent )[1] == 0x7ff00000 && !( (unsigned long*)&exponent )[0] )
	{
		if ( magnitude > 1.0 )
			*result = g_0088f3d0;
		else if ( magnitude < 1.0 )
			*result = 0.0;
		else
		{
			*result = g_0088f3d8;
			error = 1;
		}
	}
	else if ( ( (unsigned long*)&exponent )[1] == 0xfff00000 && !( (unsigned long*)&exponent )[0] )
	{
		if ( magnitude > 1.0 )
			*result = 0.0;
		else if ( magnitude < 1.0 )
			*result = g_0088f3d0;
		else
		{
			*result = g_0088f3d8;
			error = 1;
		}
	}
	else if ( ( (unsigned long*)&base )[1] == 0x7ff00000 && !( (unsigned long*)&base )[0] )
	{
		if ( exponent > 0.0 )
			*result = g_0088f3d0;
		else if ( exponent < 0.0 )
			*result = 0.0;
		else
			*result = 1.0;
	}
	else if ( ( (unsigned long*)&base )[1] == 0xfff00000 && !( (unsigned long*)&base )[0] )
	{
		int parity = fn_00740357( exponent );
		if ( exponent > 0.0 )
		{
			*(volatile double*)&exponent = parity == 1 ? -g_0088f3d0 : g_0088f3d0;
			*result = ( (volatile double*)&base )[1];
		}
		else if ( exponent < 0.0 )
		{
			( (volatile double*)&base )[1] = parity == 1 ? g_0088f3f0 : 0.0;
			*result = *(volatile double*)&exponent;
		}
		else
			*result = 1.0;
	}
	return error;
}

// HYPOTHESIS: the original stores each double and loads it back (fstp, fld), as the compiler does with
// /Op; with this unit's flags it merges the pair into one fst. Volatile locals, reference casts and
// inline helpers all give the fst.
// MATCH-ONLY: the volatile accesses keep the two stores.
// FUNCTION: STARFLEETOP 0x00740357
int fn_00740357( double value )
{
	if ( !( fn_00749b4b( value ) & 0x90 ) )
	{
		volatile double rounded = _frnd( value );
		if ( rounded == value )
		{
			value = value / g_0079e100;
			return _frnd( *(volatile double*)&value ) == value ? 2 : 1;
		}
	}
	return 0;
}

// Maps a wide string for a locale through the wide API, or through the ANSI one where the system has
// no wide version. g_00c7fffc remembers which: 1 wide, 2 ANSI.
// HYPOTHESIS: every byte agrees; only the name of the stack probe 0x007363f0 differs: _alloca calls
// it as __alloca_probe, the symbol table has the runtime's other name for the address, __chkstk.
// FUNCTION: STARFLEETOP 0x007403bc
int fn_007403bc( unsigned long locale, unsigned long flags, const wchar_t* src, int count, wchar_t* dest, int size, int page )
{
	if ( g_00c7fffc == 0 )
	{
		if ( LCMapStringW( 0, LCMAP_LOWERCASE, L"", 1, 0, 0 ) != 0 )
			g_00c7fffc = 1;
		else if ( LCMapStringA( 0, LCMAP_LOWERCASE, g_0090e434, 1, 0, 0 ) != 0 )
			g_00c7fffc = 2;
		else
			return 0;
	}
	if ( count > 0 )
		count = fn_007405c5( src, count );
	if ( g_00c7fffc == 1 )
		return LCMapStringW( locale, flags, src, count, dest, size );
	if ( g_00c7fffc == 2 )
	{
		// MATCH-ONLY: the original's frame has one word that nothing reads or writes; the unused
		// local gives it. The names and the order of the locals decide the order of their slots.
		char* result;
		int inputSize;
		char* input;
		int outputSize = 0;
		int mapped;
		if ( page == 0 )
			page = g_00c7ffec;
		inputSize = WideCharToMultiByte( page, WC_COMPOSITECHECK | WC_SEPCHARS, src, count, 0, 0, 0, 0 );
		if ( inputSize == 0 )
			return 0;
		__try
		{
			input = (char*)_alloca( inputSize );
		}
		__except ( EXCEPTION_EXECUTE_HANDLER )
		{
			input = 0;
		}
		if ( input == 0 )
			return 0;
		if ( WideCharToMultiByte( page, WC_COMPOSITECHECK | WC_SEPCHARS, src, count, input, inputSize, 0, 0 ) == 0 )
			return 0;
		mapped = LCMapStringA( locale, flags, input, inputSize, 0, 0 );
		if ( mapped == 0 )
			return 0;
		__try
		{
			result = (char*)_alloca( mapped );
		}
		__except ( EXCEPTION_EXECUTE_HANDLER )
		{
			result = 0;
		}
		if ( result == 0 )
			return 0;
		if ( LCMapStringA( locale, flags, input, inputSize, result, mapped ) == 0 )
			return 0;
		if ( flags & LCMAP_SORTKEY )
		{
			if ( size != 0 )
				strncpy( (char*)dest, result, size < mapped ? size : mapped );
		}
		else
		{
			if ( size == 0 )
				mapped = MultiByteToWideChar( page, MB_PRECOMPOSED, result, mapped, 0, 0 );
			else
				mapped = MultiByteToWideChar( page, MB_PRECOMPOSED, result, mapped, dest, size );
			if ( mapped == 0 )
				return 0;
		}
		return mapped;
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

// FUNCTION: STARFLEETOP 0x007409cf
int fn_007409cf( int fd, void* buffer, unsigned int count )
{
	char next;
	char* src;
	int total = 0;
	char* dest = (char*)buffer;
	if ( !count || ( g_00c81a20[fd >> 5][fd & 31].field_04 & 2 ) )
		return 0;

	if ( ( g_00c81a20[fd >> 5][fd & 31].field_04 & 0x48 ) &&
		g_00c81a20[fd >> 5][fd & 31].field_05 != '\n' )
	{
		*dest++ = g_00c81a20[fd >> 5][fd & 31].field_05;
		--count;
		++total;
		g_00c81a20[fd >> 5][fd & 31].field_05 = '\n';
	}

	DWORD received;
	if ( !ReadFile( g_00c81a20[fd >> 5][fd & 31].field_00, dest, count, &received, 0 ) )
	{
		DWORD error = GetLastError();
		if ( error == ERROR_ACCESS_DENIED )
		{
			errno = EBADF;
			*fn_00737762() = error;
		}
		else if ( error == ERROR_BROKEN_PIPE )
			return 0;
		else
			fn_007376e6( error );
		return -1;
	}

	total += received;
	if ( g_00c81a20[fd >> 5][fd & 31].field_04 & 0x80 )
	{
		if ( received && *(char*)buffer == '\n' )
			g_00c81a20[fd >> 5][fd & 31].field_04 |= 4;
		else
			g_00c81a20[fd >> 5][fd & 31].field_04 &= ~4;

		src = dest = (char*)buffer;
		char* end = src + total;
		while ( src < end )
		{
			if ( *src == 0x1a )
			{
				if ( !( g_00c81a20[fd >> 5][fd & 31].field_04 & 0x40 ) )
					g_00c81a20[fd >> 5][fd & 31].field_04 |= 2;
				break;
			}
			if ( *src != '\r' )
				*dest++ = *src++;
			else if ( src < end - 1 )
			{
				if ( src[1] == '\n' )
				{
					src += 2;
					*dest++ = '\n';
				}
				else
				{
					*dest++ = '\r';
					++src;
				}
			}
			else
			{
				++src;
				if ( ( !ReadFile( g_00c81a20[fd >> 5][fd & 31].field_00, &next, 1, &received, 0 ) &&
					GetLastError() ) || !received )
					*dest++ = '\r';
				else if ( g_00c81a20[fd >> 5][fd & 31].field_04 & 0x48 )
				{
					if ( next == '\n' )
						*dest++ = '\n';
					else
					{
						*dest++ = '\r';
						g_00c81a20[fd >> 5][fd & 31].field_05 = next;
					}
				}
				else if ( dest == buffer && next == '\n' )
					*dest++ = '\n';
				else
				{
					fn_0073c826( fd, -1, 1 );
					if ( next != '\n' )
						*dest++ = '\r';
				}
			}
		}
		total = dest - (char*)buffer;
	}
	return total;
}

// FUNCTION: STARFLEETOP 0x00740ba8
void fn_00740ba8()
{
	fn_00740ba8_File* entry = (fn_00740ba8_File*)malloc( 32 * sizeof( fn_00740ba8_File ) );
	if ( !entry )
		_amsg_exit( 27 );
	g_00c81a20[0] = entry;
	g_00c81b20 = 32;
	for ( ; entry < g_00c81a20[0] + 32; ++entry )
	{
		entry->field_04 = 0;
		entry->field_00 = INVALID_HANDLE_VALUE;
		entry->field_08 = 0;
		entry->field_05 = '\n';
	}

	STARTUPINFOA info;
	GetStartupInfoA( &info );
	if ( info.cbReserved2 && info.lpReserved2 )
	{
		int count = *(int*)info.lpReserved2;
		unsigned char* flags = info.lpReserved2 + sizeof( int );
		HANDLE* handles = (HANDLE*)( flags + count );
		if ( count >= 2048 )
			count = 2048;
		for ( int block = 1; g_00c81b20 < count; ++block )
		{
			entry = (fn_00740ba8_File*)malloc( 32 * sizeof( fn_00740ba8_File ) );
			if ( !entry )
			{
				count = g_00c81b20;
				break;
			}
			g_00c81a20[block] = entry;
			g_00c81b20 += 32;
			for ( ; entry < g_00c81a20[block] + 32; ++entry )
			{
				entry->field_04 = 0;
				entry->field_00 = INVALID_HANDLE_VALUE;
				entry->field_08 = 0;
				entry->field_05 = '\n';
			}
		}
		for ( int fd = 0; fd < count; ++fd, ++handles, ++flags )
		{
			if ( *handles != INVALID_HANDLE_VALUE && ( *flags & 1 ) &&
				( ( *flags & 8 ) || GetFileType( *handles ) != FILE_TYPE_UNKNOWN ) )
			{
				entry = &g_00c81a20[fd >> 5][fd & 31];
				entry->field_00 = *handles;
				entry->field_04 = *flags;
			}
		}
	}

	for ( int index = 0; index < 3; ++index )
	{
		entry = &g_00c81a20[0][index];
		if ( entry->field_00 == INVALID_HANDLE_VALUE )
		{
			entry->field_04 = 0x81;
			HANDLE handle = GetStdHandle( index == 0 ? STD_INPUT_HANDLE :
				index == 1 ? STD_OUTPUT_HANDLE : STD_ERROR_HANDLE );
			DWORD type;
			if ( handle == INVALID_HANDLE_VALUE || ( type = GetFileType( handle ) ) == FILE_TYPE_UNKNOWN )
				entry->field_04 |= 0x40;
			else
			{
				entry->field_00 = handle;
				if ( ( type & 0xff ) == FILE_TYPE_CHAR )
					entry->field_04 |= 0x40;
				else if ( ( type & 0xff ) == FILE_TYPE_PIPE )
					entry->field_04 |= 8;
			}
		}
		else
			entry->field_04 |= 0x80;
	}
	SetHandleCount( g_00c81b20 );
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

// FUNCTION: STARFLEETOP 0x00740d92
void fn_00740d92()
{
	BOOL substituted;
	int negative = 0;
	fn_0073b130( 12 );
	g_00c80000 = 0;
	g_0088f678 = g_0088f688 = -1;
	char* zone = fn_00749da2( "TZ" );
	if ( !zone )
	{
		fn_0073b191( 12 );
		if ( GetTimeZoneInformation( &g_00c80008 ) != TIME_ZONE_ID_INVALID )
		{
			g_00c80000 = 1;
			g_0088f5e4 = g_00c80008.Bias * 60;
			if ( g_00c80008.StandardDate.wMonth )
				g_0088f5e4 += g_00c80008.StandardBias * 60;
			if ( g_00c80008.DaylightDate.wMonth && g_00c80008.DaylightBias )
			{
				g_0088f5e8 = 1;
				g_0088f5ec = ( g_00c80008.DaylightBias - g_00c80008.StandardBias ) * 60;
			}
			else
			{
				g_0088f5e8 = 0;
				g_0088f5ec = 0;
			}

			if ( WideCharToMultiByte( g_00c7ffec, WC_COMPOSITECHECK | WC_SEPCHARS,
				g_00c80008.StandardName, -1, g_0088f670[0], 63, 0, &substituted ) && !substituted )
				g_0088f670[0][63] = 0;
			else
				g_0088f670[0][0] = 0;
			if ( WideCharToMultiByte( g_00c7ffec, WC_COMPOSITECHECK | WC_SEPCHARS,
				g_00c80008.DaylightName, -1, g_0088f670[1], 63, 0, &substituted ) && !substituted )
				g_0088f670[1][63] = 0;
			else
				g_0088f670[1][0] = 0;
		}
		return;
	}

	if ( !*zone || ( g_00c800b4 && !strcmp( zone, g_00c800b4 ) ) )
	{
		fn_0073b191( 12 );
		return;
	}
	free( g_00c800b4 );
	g_00c800b4 = (char*)malloc( strlen( zone ) + 1 );
	if ( !g_00c800b4 )
	{
		fn_0073b191( 12 );
		return;
	}
	fn_007364c0( g_00c800b4, zone );
	fn_0073b191( 12 );

	strncpy( g_0088f670[0], zone, 3 );
	g_0088f670[0][3] = 0;
	zone += 3;
	if ( *zone == '-' )
	{
		negative = 1;
		++zone;
	}
	g_0088f5e4 = fn_0073641f( zone ) * 3600;
	while ( *zone == '+' || ( *zone >= '0' && *zone <= '9' ) )
		++zone;
	if ( *zone == ':' )
	{
		g_0088f5e4 += fn_0073641f( ++zone ) * 60;
		while ( *zone >= '0' && *zone <= '9' )
			++zone;
		if ( *zone == ':' )
		{
			g_0088f5e4 += fn_0073641f( ++zone );
			while ( *zone >= '0' && *zone <= '9' )
				++zone;
		}
	}
	if ( negative )
		g_0088f5e4 = -g_0088f5e4;
	g_0088f5e8 = *zone;
	if ( g_0088f5e8 )
	{
		strncpy( g_0088f670[1], zone, 3 );
		g_0088f670[1][3] = 0;
	}
	else
		g_0088f670[1][0] = 0;
}
