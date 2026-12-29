// Unit:      unsorted/fn_0074B000.cpp
// Functions: 0x0074b0aa to 0x0074bfb3, 34 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <windows.h>
#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>

extern char** g_00c7ff98;
int fn_0074b590( const char* first, const char* second, unsigned int length );

// The definition in fn_00740000.cpp has a 36-byte stride and the mode bits at +4.
struct fn_00740ba8_File;
extern fn_00740ba8_File* g_00c81a20[];

extern "C" void __cdecl _amsg_exit( int code );
char* fn_0073a6a6( const char* src );

extern wchar_t** g_00c7ffa0;
int fn_0074bb4c( char* assignment, int update );

extern int g_00c819fc;
void fn_0074b140( int value, char** out, unsigned int* left );

extern int g_00c81b3c;
extern unsigned char g_00c81c41[];
void fn_0073b130( int lock );
void fn_0073b191( int lock );

extern wchar_t g_00c802bc[4];
extern int g_0088eddc;
extern unsigned short* g_0088ebd0;
int fn_0074b7b1( unsigned long locale, unsigned long kind, char* out, int count, int page );
int fn_0074b69e( unsigned long locale, unsigned long kind, wchar_t* out, int count, int page );

extern char** g_00c7ff9c;
unsigned char* fn_0074bd92( const unsigned char* text, unsigned int ch );
char** fn_0074bd2b( char** source );
int fn_0074b5cf();
int fn_0074bcd3( const char* name, unsigned int length );
void fn_007364c0( char* dst, const char* src );

// FUNCTION: STARFLEETOP 0x0074b0aa
void fn_0074b0aa( const char* src, char** out, unsigned int* left )
{
	while ( *left && *src )
	{
		*(*out)++ = *src++;
		--*left;
	}
}

// FUNCTION: STARFLEETOP 0x0074b0d1
void fn_0074b0d1( int value, unsigned int width, char** out, unsigned int* left )
{
	unsigned int written = 0;
	if ( g_00c819fc )
		fn_0074b140( value, out, left );
	else if ( width < *left )
	{
		while ( --width != (unsigned int)-1 )
		{
			(*out)[width] = (char)( value % 10 + '0' );
			value /= 10;
			++written;
		}
		*out += written;
		*left -= written;
	}
	else
		*left = 0;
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

// FUNCTION: STARFLEETOP 0x0074b458
int fn_0074b458( int mode, unsigned long locale, unsigned long kind, void* out )
{
	if ( mode == 1 )
	{
		char buffer[128];
		char* text = buffer;
		int allocated = 0;
		int count = fn_0074b7b1( locale, kind, buffer, sizeof( buffer ), 0 );
		if ( !count )
		{
			if ( GetLastError() != ERROR_INSUFFICIENT_BUFFER )
				return -1;
			count = fn_0074b7b1( locale, kind, 0, 0, 0 );
			if ( !count )
				return -1;
			text = (char*)malloc( count );
			if ( !text )
				return -1;
			allocated = 1;
			count = fn_0074b7b1( locale, kind, text, count, 0 );
			if ( !count )
				goto release;
		}
		*(char**)out = (char*)malloc( count );
		if ( !*(char**)out )
		{
			if ( allocated )
			{
release:
				free( text );
			}
			return -1;
		}
		strncpy( *(char**)out, text, count );
		if ( allocated )
			free( text );
	}
	else if ( mode == 0 )
	{
		if ( !fn_0074b69e( locale, kind, g_00c802bc, 4, 0 ) )
			return -1;
		char* result = (char*)out;
		*result = 0;
		for ( int index = 0; index < 4; ++index )
		{
			unsigned char digit = (unsigned char)g_00c802bc[index];
			if ( !( g_0088eddc > 1 ? _isctype( digit, 4 ) : g_0088ebd0[digit] & 4 ) )
				break;
			*result = (char)( *result * 10 + digit - '0' );
		}
	}
	else
		return -1;
	return 0;
}

// FUNCTION: STARFLEETOP 0x0074b5cf
int fn_0074b5cf()
{
	for ( wchar_t** entry = g_00c7ffa0; *entry; ++entry )
	{
		int size = WideCharToMultiByte( CP_OEMCP, 0, *entry, -1, 0, 0, 0, 0 );
		if ( !size )
			return -1;
		char* text = (char*)malloc( size );
		if ( !text || !WideCharToMultiByte( CP_OEMCP, 0, *entry, -1, text, size, 0, 0 ) )
			return -1;
		fn_0074bb4c( text, 0 );
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0074b63d
int fn_0074b63d( int fd, int mode )
{
	unsigned char& flags = ( (unsigned char*)g_00c81a20[fd >> 5] )[36 * ( fd & 31 ) + 4];
	int old = flags & 0x80;
	if ( mode == _O_BINARY )
		flags &= ~0x80;
	else if ( mode == _O_TEXT )
		flags |= 0x80;
	else
	{
		errno = EINVAL;
		return -1;
	}
	return old ? _O_TEXT : _O_BINARY;
}

// FUNCTION: STARFLEETOP 0x0074bb4c
int fn_0074bb4c( char* assignment, int update )
{
	if ( !assignment )
		return -1;
	char* equals = (char*)fn_0074bd92( (unsigned char*)assignment, '=' );
	if ( !equals || assignment == equals )
		return -1;
	int remove = !equals[1];
	if ( g_00c7ff98 == g_00c7ff9c )
		g_00c7ff98 = fn_0074bd2b( g_00c7ff98 );

	if ( !g_00c7ff98 )
	{
		if ( update && g_00c7ffa0 )
		{
			if ( fn_0074b5cf() )
				return -1;
		}
		else
		{
			if ( remove )
				return 0;
			g_00c7ff98 = (char**)malloc( sizeof( char* ) );
			if ( !g_00c7ff98 )
				return -1;
			*g_00c7ff98 = 0;
			if ( !g_00c7ffa0 )
			{
				g_00c7ffa0 = (wchar_t**)malloc( sizeof( wchar_t* ) );
				if ( !g_00c7ffa0 )
					return -1;
				*g_00c7ffa0 = 0;
			}
		}
	}

	char** entries = g_00c7ff98;
	int index = fn_0074bcd3( assignment, equals - assignment );
	if ( index >= 0 && *entries )
	{
		if ( remove )
		{
			free( entries[index] );
			while ( entries[index] )
			{
				entries[index] = entries[index + 1];
				++index;
			}
			char** smaller = (char**)realloc( entries, index * sizeof( char* ) );
			if ( smaller )
				g_00c7ff98 = smaller;
		}
		else
			entries[index] = assignment;
	}
	else
	{
		if ( remove )
			return 0;
		if ( index < 0 )
			index = -index;
		entries = (char**)realloc( entries, ( index + 2 ) * sizeof( char* ) );
		if ( !entries )
			return -1;
		entries[index] = assignment;
		entries[index + 1] = 0;
		g_00c7ff98 = entries;
	}

	if ( update )
	{
		char* copy = (char*)malloc( strlen( assignment ) + 2 );
		if ( copy )
		{
			fn_007364c0( copy, assignment );
			char* value = copy + ( equals - assignment );
			*value++ = 0;
			SetEnvironmentVariableA( copy, remove ? 0 : value );
			free( copy );
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0074bcd3
int fn_0074bcd3( const char* name, unsigned int length )
{
	char** entry = g_00c7ff98;
	while ( *entry )
	{
		if ( !fn_0074b590( name, *entry, length ) &&
			( (*entry)[length] == '=' || !(*entry)[length] ) )
			return entry - g_00c7ff98;
		++entry;
	}
	return -( entry - g_00c7ff98 );
}

// FUNCTION: STARFLEETOP 0x0074bd2b
char** fn_0074bd2b( char** source )
{
	int count = 0;
	if ( !source )
		return 0;
	char** cursor = source;
	while ( *cursor++ )
		++count;

	char** dest = (char**)malloc( ( count + 1 ) * sizeof( char* ) );
	char** copy = dest;
	if ( !dest )
		_amsg_exit( 9 );
	cursor = source;
	while ( *cursor )
		*dest++ = fn_0073a6a6( *cursor++ );
	*dest = 0;
	return copy;
}

// FUNCTION: STARFLEETOP 0x0074bd92
unsigned char* fn_0074bd92( const unsigned char* text, unsigned int ch )
{
	if ( !g_00c81b3c )
		return (unsigned char*)strchr( (const char*)text, ch );
	fn_0073b130( 25 );
	unsigned short current;
	while ( ( current = *text ) != 0 )
	{
		if ( g_00c81c41[(unsigned char)current] & 4 )
		{
			if ( !*++text )
			{
				fn_0073b191( 25 );
				return 0;
			}
			if ( ch == ( ( (unsigned int)current << 8 ) | *text ) )
			{
				fn_0073b191( 25 );
				return (unsigned char*)text - 1;
			}
		}
		else if ( ch == current )
			break;
		++text;
	}
	fn_0073b191( 25 );
	return ch == current ? (unsigned char*)text : 0;
}
