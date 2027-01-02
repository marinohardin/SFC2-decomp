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
#include <time.h>
#include <xstring>	// MATCH-ONLY: not <string>, which brings the library's inline runtime_error, declared below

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

// HYPOTHESIS: the locale's time strings; only the two at the end are used here.
struct fn_0074b189_Strings
{
	char* field_00[38];
	char* field_98[2];
};
void fn_0074acbb( char specifier, const tm* time, char** out, unsigned int* left, fn_0074b189_Strings* strings );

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
extern "C" char* __cdecl strcpy( char* aDest, const char* aSource );

#include <malloc.h>

// The C++ library's exception classes; this unit defines runtime_error's members.
#define RUNTIME_ERROR_MEMBERS_DECLARED
#include "unsorted/logic_error.h"












#include <xiosbase>

extern unsigned long g_00c81d44;
extern int g_00c81b24;
int fn_0074b8cf( unsigned long locale, unsigned long flags, const char* first, int firstCount, const char* second, int secondCount, int page );

extern int g_00c802c4;
extern int g_00c802c8;
extern unsigned int g_00c7ffec;
extern int g_00c802cc;
extern char g_0090e434[];
unsigned int fn_0073eddf( const char* text, unsigned int limit );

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
		for ( --width; width + 1; --width )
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

// FUNCTION: STARFLEETOP 0x0074b189
void fn_0074b189( const char* format, const tm* time, char** out, unsigned int* left, fn_0074b189_Strings* strings )
{
	while ( *format && *left )
	{
		char specifier = 0;
		const char* next;
		int repeat;
		g_00c819fc = 0;
		for ( repeat = 0, next = format; *next++ == *format; ++repeat )
			;
		--next;

		switch ( *format )
		{
		case 'M':
			switch ( repeat )
			{
			case 1:
				g_00c819fc = 1;
			case 2:
				specifier = 'm';
				break;
			case 3:
				specifier = 'b';
				break;
			case 4:
				specifier = 'B';
				break;
			}
			break;
		case 'd':
			switch ( repeat )
			{
			case 1:
				g_00c819fc = 1;
			case 2:
				specifier = 'd';
				break;
			case 3:
				specifier = 'a';
				break;
			case 4:
				specifier = 'A';
				break;
			}
			break;
		case 'y':
			switch ( repeat )
			{
			case 2:
				specifier = 'y';
				break;
			case 4:
				specifier = 'Y';
				break;
			}
			break;
		case 'h':
			switch ( repeat )
			{
			case 1:
				g_00c819fc = 1;
			case 2:
				specifier = 'I';
				break;
			}
			break;
		case 'H':
			switch ( repeat )
			{
			case 1:
				g_00c819fc = 1;
			case 2:
				specifier = 'H';
				break;
			}
			break;
		case 'm':
			switch ( repeat )
			{
			case 1:
				g_00c819fc = 1;
			case 2:
				specifier = 'M';
				break;
			}
			break;
		case 's':
			switch ( repeat )
			{
			case 1:
				g_00c819fc = 1;
			case 2:
				specifier = 'S';
				break;
			}
			break;
		case 'A':
		case 'a':
			if ( !stricmp( format, "am/pm" ) )
				next = format + 5;
			else if ( !stricmp(format, "a/p" ) )
				next = format + 3;
			specifier = 'p';
			break;
		case 't':
		{
			char* half;
			if ( time->tm_hour <= 11 )
				half = strings->field_98[0];
			else
				half = strings->field_98[1];
			while ( repeat > 0 && *left > 0 )
			{
				if ( g_0088ebd0[(unsigned char)*half] & 0x8000 && *left > 1 )
				{
					*(*out)++ = *half++;
					--*left;
				}
				*(*out)++ = *half++;
				--*left;
				--repeat;
			}
			format = next;
			continue;
		}
		case '\'':
			if ( repeat & 1 )
			{
				format += repeat;
				while ( *format && *left )
				{
					if ( *format == '\'' )
					{
						++format;
						break;
					}
					if ( g_0088ebd0[(unsigned char)*format] & 0x8000 && *left > 1 )
					{
						*(*out)++ = *format++;
						--*left;
					}
					*(*out)++ = *format++;
					--*left;
				}
			}
			else
				format += repeat;
			continue;
		}

		if ( specifier )
		{
			fn_0074acbb( specifier, time, out, left, strings );
			format = next;
		}
		else
		{
			if ( g_0088ebd0[(unsigned char)*format] & 0x8000 )
			{
				*(*out)++ = *format++;
				--*left;
			}
			*(*out)++ = *format++;
			--*left;
		}
	}
}

// HYPOTHESIS: in mode 0 the original keeps the digit in bl and writes each zero as an immediate; ours keeps zero in ebx and spills the digit.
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

// FUNCTION: STARFLEETOP 0x0074b590
int fn_0074b590( const char* first, const char* second, unsigned int length )
{
	if ( !length )
		return 0;
	int result = fn_0074b8cf( g_00c81d44, NORM_IGNORECASE, first, length, second, length, g_00c81b24 );
	if ( !result )
		return 0x7fffffff;
	return result - 2;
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

// Reads a locale setting as wide text, converting it where only the ANSI API works. g_00c802c4
// remembers which one does: 1 wide, 2 ANSI.
// HYPOTHESIS: every byte agrees; only the name of the stack probe 0x007363f0 differs: _alloca calls
// it as __alloca_probe, the symbol table has the runtime's other name for the address, __chkstk.
// FUNCTION: STARFLEETOP 0x0074b69e
int fn_0074b69e( unsigned long locale, unsigned long kind, wchar_t* out, int count, int page )
{
	if ( g_00c802c4 == 0 )
	{
		if ( GetLocaleInfoW( 0, LOCALE_ILANGUAGE, 0, 0 ) != 0 )
			g_00c802c4 = 1;
		else if ( GetLocaleInfoA( 0, LOCALE_ILANGUAGE, 0, 0 ) != 0 )
			g_00c802c4 = 2;
		else
			return 0;
	}
	if ( g_00c802c4 == 1 )
		return GetLocaleInfoW( locale, kind, out, count );
	if ( g_00c802c4 == 2 )
	{
		// MATCH-ONLY: the original's frame has one word that nothing reads or writes; the unused
		// local gives it.
		int mapped = 0;
		int size;
		char* text;
		if ( page == 0 )
			page = g_00c7ffec;
		size = GetLocaleInfoA( locale, kind, 0, 0 );
		if ( size == 0 )
			return 0;
		__try
		{
			text = (char*)_alloca( size );
		}
		__except ( EXCEPTION_EXECUTE_HANDLER )
		{
			text = 0;
		}
		if ( text == 0 )
			return 0;
		if ( GetLocaleInfoA( locale, kind, text, size ) == 0 )
			return 0;
		if ( count == 0 )
			return MultiByteToWideChar( page, MB_PRECOMPOSED, text, -1, 0, 0 );
		else
			return MultiByteToWideChar( page, MB_PRECOMPOSED, text, -1, out, count );
	}
	return 0;
}

// Reads a locale setting as ANSI text, converting it where the wide API works. g_00c802c8 remembers
// which one does: 1 wide, 2 ANSI.
// HYPOTHESIS: every byte agrees; only the name of the stack probe 0x007363f0 differs: _alloca calls
// it as __alloca_probe, the symbol table has the runtime's other name for the address, __chkstk.
// FUNCTION: STARFLEETOP 0x0074b7b1
int fn_0074b7b1( unsigned long locale, unsigned long kind, char* out, int count, int page )
{
	if ( g_00c802c8 == 0 )
	{
		if ( GetLocaleInfoW( 0, LOCALE_ILANGUAGE, 0, 0 ) != 0 )
			g_00c802c8 = 1;
		else if ( GetLocaleInfoA( 0, LOCALE_ILANGUAGE, 0, 0 ) != 0 )
			g_00c802c8 = 2;
		else
			return 0;
	}
	if ( g_00c802c8 == 2 )
		return GetLocaleInfoA( locale, kind, out, count );
	if ( g_00c802c8 == 1 )
	{
		// MATCH-ONLY: the original's frame has one word that nothing reads or writes; the unused
		// local gives it.
		int mapped = 0;
		int size;
		wchar_t* text;
		if ( page == 0 )
			page = g_00c7ffec;
		size = GetLocaleInfoW( locale, kind, 0, 0 );
		if ( size == 0 )
			return 0;
		__try
		{
			text = (wchar_t*)_alloca( size * sizeof( wchar_t ) );
		}
		__except ( EXCEPTION_EXECUTE_HANDLER )
		{
			text = 0;
		}
		if ( text == 0 )
			return 0;
		if ( GetLocaleInfoW( locale, kind, text, size ) == 0 )
			return 0;
		if ( count == 0 )
			return WideCharToMultiByte( page, WC_COMPOSITECHECK | WC_SEPCHARS, text, -1, 0, 0, 0, 0 );
		else
			return WideCharToMultiByte( page, WC_COMPOSITECHECK | WC_SEPCHARS, text, -1, out, count, 0, 0 );
	}
	return 0;
}

// Compares two ANSI strings by a locale's rules, through wide copies where the wide API works.
// g_00c802cc remembers which one does: 1 wide, 2 ANSI. Returns 1 less, 2 equal, 3 greater, 0 failed.
// HYPOTHESIS: every byte agrees; only the name of the stack probe 0x007363f0 differs: _alloca calls
// it as __alloca_probe, the symbol table has the runtime's other name for the address, __chkstk.
// FUNCTION: STARFLEETOP 0x0074b8cf
int fn_0074b8cf( unsigned long locale, unsigned long flags, const char* first, int firstCount, const char* second, int secondCount, int page )
{
	if ( g_00c802cc == 0 )
	{
		if ( CompareStringW( 0, 0, L"", 1, L"", 1 ) != 0 )
			g_00c802cc = 1;
		else if ( CompareStringA( 0, 0, g_0090e434, 1, g_0090e434, 1 ) != 0 )
			g_00c802cc = 2;
		else
			return 0;
	}
	if ( firstCount > 0 )
		firstCount = fn_0073eddf( first, firstCount );
	if ( secondCount > 0 )
		secondCount = fn_0073eddf( second, secondCount );
	if ( g_00c802cc == 2 )
		return CompareStringA( locale, flags, first, firstCount, second, secondCount );
	if ( g_00c802cc == 1 )
	{
		// MATCH-ONLY: the names and the order of the locals decide the order of their stack slots.
		int size1;
		int size2;
		wchar_t* copy1;
		wchar_t* copy2;
		if ( page == 0 )
			page = g_00c7ffec;
		if ( firstCount == 0 || secondCount == 0 )
		{
			unsigned char* range;
			CPINFO info;
			if ( firstCount == secondCount )
				return 2;
			if ( secondCount > 1 )
				return 1;
			if ( firstCount > 1 )
				return 3;
			if ( !GetCPInfo( page, &info ) )
				return 0;
			if ( firstCount > 0 )
			{
				if ( info.MaxCharSize < 2 )
					return 3;
				for ( range = info.LeadByte; range[0] && range[1]; range += 2 )
					if ( *(unsigned char*)first >= range[0] && *(unsigned char*)first <= range[1] )
						return 2;
				return 3;
			}
			if ( secondCount > 0 )
			{
				if ( info.MaxCharSize < 2 )
					return 1;
				for ( range = info.LeadByte; range[0] && range[1]; range += 2 )
					if ( *(unsigned char*)second >= range[0] && *(unsigned char*)second <= range[1] )
						return 2;
				return 1;
			}
		}
		size1 = MultiByteToWideChar( page, MB_PRECOMPOSED | MB_ERR_INVALID_CHARS, first, firstCount, 0, 0 );
		if ( size1 == 0 )
			return 0;
		__try
		{
			copy1 = (wchar_t*)_alloca( size1 * sizeof( wchar_t ) );
		}
		__except ( EXCEPTION_EXECUTE_HANDLER )
		{
			copy1 = 0;
		}
		if ( copy1 == 0 )
			return 0;
		if ( MultiByteToWideChar( page, MB_PRECOMPOSED, first, firstCount, copy1, size1 ) == 0 )
			return 0;
		size2 = MultiByteToWideChar( page, MB_PRECOMPOSED | MB_ERR_INVALID_CHARS, second, secondCount, 0, 0 );
		if ( size2 == 0 )
			return 0;
		__try
		{
			copy2 = (wchar_t*)_alloca( size2 * sizeof( wchar_t ) );
		}
		__except ( EXCEPTION_EXECUTE_HANDLER )
		{
			copy2 = 0;
		}
		if ( copy2 == 0 )
			return 0;
		if ( MultiByteToWideChar( page, MB_PRECOMPOSED, second, secondCount, copy2, size2 ) == 0 )
			return 0;
		return CompareStringW( locale, flags, copy1, size1, copy2, size2 );
	}
	else
		return 0;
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
			strcpy( copy, assignment );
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

// FUNCTION: STARFLEETOP 0x0074be30
void std::ios_base::clear( iostate state, bool rethrow )
{
	_State = (iostate)( state & 7 );
	if ( ( _State & _Except ) == 0 )
		return;
	if ( rethrow )
		throw;
	throw failure( _State & _Except & badbit ? "ios::badbit set"
		: _State & _Except & failbit ? "ios::failbit set" : "ios::eofbit set" );
}

// FUNCTION: STARFLEETOP 0x0074becc
std::runtime_error::runtime_error( const string& what )
	: exception( "" ), _Str( what )
{
}

// FUNCTION: STARFLEETOP 0x0074bf30
inline const char* std::logic_error::what() const
{
	return _Str.c_str();
}

// FUNCTION: STARFLEETOP 0x0074bf3d
void std::runtime_error::_Doraise() const
{
	throw *this;
}

// FUNCTION: STARFLEETOP 0x0074bf97
// FUNCTION: STARFLEETOP 0x0074bf5a
std::runtime_error::~runtime_error()
{
}

// FUNCTION: STARFLEETOP 0x0074bfb3
std::runtime_error::runtime_error( const runtime_error& that )
	: exception( that ), _Str( that._Str )
{
}

// MATCH-ONLY: never called; the call kept out of line makes VC6 emit 0x0074bf30, which is inline here
// as in the library's header.
#pragma inline_depth( 0 )
void fn_emit_0074bf30( const std::logic_error* p )
{
	typedef std::logic_error tError;
	p->tError::what();
}
#pragma inline_depth()
