// Unit:      unsorted/fn_00756E17.cpp
// Functions: 0x00756e17 to 0x00756fce, 4 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <windows.h>
#include <stdio.h>
#include <wchar.h>
#include <xlocinfo.h>




extern int g_00c81d48;
extern long g_00c81d4c;
void fn_0073b130( int lock );
void fn_0073b191( int lock );
extern unsigned long g_00c7ffd8;
extern unsigned int g_00c7fff0;


int fn_00756e7a( wchar_t* out, const char* bytes, size_t count, mbstate_t* state, const _Cvtvec* cvt );

// FUNCTION: STARFLEETOP 0x00756e17
int __cdecl _Mbrtowc( wchar_t* out, const char* bytes, size_t count,
	mbstate_t* state, const _Cvtvec* cvt )
{
	InterlockedIncrement( &g_00c81d4c );
	int locked = 0;
	if ( g_00c81d48 )
	{
		InterlockedDecrement( &g_00c81d4c );
		fn_0073b130( 19 );
		locked = 1;
	}
	int result = fn_00756e7a( out, bytes, count, state, cvt );
	if ( locked )
		fn_0073b191( 19 );
	else
		InterlockedDecrement( &g_00c81d4c );
	return result;
}

// FUNCTION: STARFLEETOP 0x00756f8d
wint_t __cdecl btowc( int c )
{
	if ( c == EOF )
		return WEOF;
	char byte = (char)c;
	mbstate_t state = 0;
	wchar_t result;
	return _Mbrtowc( &result, &byte, 1, &state, 0 ) < 0 ? WEOF : result;
}

// FUNCTION: STARFLEETOP 0x00756fce
_Collvec fn_00756fce()
{
	InterlockedIncrement( &g_00c81d4c );
	int locked = 0;
	if ( g_00c81d48 )
	{
		InterlockedDecrement( &g_00c81d4c );
		fn_0073b130( 19 );
		locked = 1;
	}
	_Collvec result;
	result._Hand = g_00c7ffd8;
	result._Page = g_00c7fff0;
	if ( locked )
		fn_0073b191( 19 );
	else
		InterlockedDecrement( &g_00c81d4c );
	return result;
}
