// Unit:      unsorted/fn_0074CDB0.cpp
// Functions: 0x0074cdb0 to 0x0074cfd7, 6 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <windows.h>
#include <xlocinfo.h>


extern int g_00c81d48;
extern long g_00c81d4c;
void fn_0073b130( int lock );
void fn_0073b191( int lock );
extern unsigned long g_00c7ffdc;
int fn_0074ce47( int ch, const _Ctypevec* table );


int fn_0074d056( int ch, const _Ctypevec* table );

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
