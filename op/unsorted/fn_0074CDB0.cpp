// Unit:      unsorted/fn_0074CDB0.cpp
// Functions: 0x0074cdb0 to 0x0074cfd7, 6 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <windows.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <xlocinfo.h>

extern int g_00c81d48;
extern long g_00c81d4c;
void fn_0073b130( int lock );
void fn_0073b191( int lock );
extern unsigned long g_00c7ffdc;
int fn_0074ce47( int ch, const _Ctypevec* table );

int fn_0074d056( int ch, const _Ctypevec* table );

extern unsigned long g_00c7ffd8;
extern unsigned int g_00c7ffec;
extern unsigned short* g_0088ebd0;

extern int g_0088eddc;
int fn_0073ebbb( unsigned long locale, unsigned long flags, const char* src, int count,
	char* dst, int capacity, int page, int strict );

void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x0074cdb0
void fn_0074cdb0()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x0074cdbc
void fn_0074cdbc()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x0074cdc8
int __cdecl _Tolower( int ch, const _Ctypevec* table )
{
	int locked;
	unsigned long locale;
	if ( !table )
		locale = g_00c7ffdc;
	else
		locale = table->_Hand;
	if ( !locale )
		return ch >= 'A' && ch <= 'Z' ? ch + 32 : ch;

	InterlockedIncrement( &g_00c81d4c );
	if ( g_00c81d48 )
	{
		InterlockedDecrement( &g_00c81d4c );
		fn_0073b130( 19 );
		locked = 1;
	}
	else
		locked = 0;
	ch = fn_0074ce47( ch, table );
	if ( locked )
		fn_0073b191( 19 );
	else
		InterlockedDecrement( &g_00c81d4c );
	return ch;
}

// FUNCTION: STARFLEETOP 0x0074ce47
int fn_0074ce47( int ch, const _Ctypevec* table )
{
	unsigned long locale;
	unsigned int page;
	if ( !table )
	{
		locale = g_00c7ffdc;
		page = g_00c7ffec;
	}
	else
	{
		locale = table->_Hand;
		page = table->_Page;
	}

	if ( !locale )
	{
		if ( ch >= 'A' && ch <= 'Z' )
			ch += 'a' - 'A';
		return ch;
	}
	if ( ch < 256 && !( g_0088eddc > 1 ? _isctype( ch, 1 ) : g_0088ebd0[ch] & 1 ) )
		return ch;

	char src[3];
	unsigned char dest[3];
	int length;
	if ( g_0088ebd0[(unsigned char)( ch >> 8 )] & 0x8000 )
	{
		src[0] = (char)( ch >> 8 );
		src[1] = (char)ch;
		src[2] = 0;
		length = 2;
	}
	else
	{
		src[0] = (char)ch;
		src[1] = 0;
		length = 1;
	}
	int count = fn_0073ebbb( locale, LCMAP_LOWERCASE, src, length, (char*)dest, 3, page, 1 );
	if ( !count )
		return ch;
	else
		return count == 1 ? dest[0] : ( ( dest[1] << 8 ) | dest[0] );
}

// FUNCTION: STARFLEETOP 0x0074cf2f
_Ctypevec __cdecl _Getctype()
{
	_Ctypevec result;
	int locked;
	InterlockedIncrement( &g_00c81d4c );
	if ( g_00c81d48 )
	{
		InterlockedDecrement( &g_00c81d4c );
		fn_0073b130( 19 );
		locked = 1;
	}
	else
		locked = 0;

	result._Hand = g_00c7ffd8;
	result._Page = g_00c7ffec;
	short* copy = (short*)malloc( 256 * sizeof( short ) );
	result._Table = copy;
	if ( copy )
	{
		memcpy( copy, g_0088ebd0, 256 * sizeof( short ) );
		result._Delfl = 1;
	}
	else
	{
		result._Table = (const short*)g_0088ebd0;
		result._Delfl = 0;
	}
	if ( locked )
		fn_0073b191( 19 );
	else
		InterlockedDecrement( &g_00c81d4c );
	return result;
}

// FUNCTION: STARFLEETOP 0x0074cfd7
int __cdecl _Toupper( int ch, const _Ctypevec* table )
{
	int locked;
	unsigned long locale;
	if ( !table )
		locale = g_00c7ffdc;
	else
		locale = table->_Hand;
	if ( !locale )
		{
		if ( ch >= 'a' && ch <= 'z' )
			ch -= 'a' - 'A';
		return ch;
	}

	InterlockedIncrement( &g_00c81d4c );
	if ( g_00c81d48 )
	{
		InterlockedDecrement( &g_00c81d4c );
		fn_0073b130( 19 );
		locked = 1;
	}
	else
		locked = 0;
	ch = fn_0074d056( ch, table );
	if ( locked )
		fn_0073b191( 19 );
	else
		InterlockedDecrement( &g_00c81d4c );
	return ch;
}
