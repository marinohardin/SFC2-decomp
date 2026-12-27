// Unit:      unsorted/fn_006C9000.cpp
// Functions: 0x006c9980 to 0x006c9f50, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <string.h>

extern char g_00c7dffc[];

// HYPOTHESIS: returns a copy of the value that follows key in text, up to the next backslash
// and at most 255 characters, in a static buffer.
// FUNCTION: STARFLEETOP 0x006c9b80
char* fn_006c9b80( char* text, const char* key )
{
	char* value = strstr( text, key );
	if ( !value )
		return 0;
	value += strlen( key );
	size_t length = strcspn( value, "\\" );
	length = length < 255 ? length : 255;
	memcpy( g_00c7dffc, value, length );
	g_00c7dffc[length] = 0;
	return g_00c7dffc;
}

// HYPOTHESIS: a callback and its context; the argument types come from the constants 0x006c9c30
// passes.
struct fn_006c9bf0_callback
{
	void (*m0)( int, int, const char*, int, const char*, void* );
	void* m4;
};

// FUNCTION: STARFLEETOP 0x006c9bf0
void fn_006c9bf0( fn_006c9bf0_callback* callback, int a2, int a3, const char* a4, int a5, const char* a6 )
{
	if ( callback->m0 )
		callback->m0( a2, a3, a4, a5, a6, callback->m4 );
	delete callback;
}

// FUNCTION: STARFLEETOP 0x006c9c30
int fn_006c9c30( fn_006c9bf0_callback* callback )
{
	fn_006c9bf0( callback, 0, 0, "", 0, "" );
	return 1;
}

// HYPOTHESIS: the argument types are unknown; 0x006c9c60 passes its own through.
void fn_006c9c90( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8 );

// FUNCTION: STARFLEETOP 0x006c9c60
void fn_006c9c60( int a1, int a2, int a3, int a4 )
{
	fn_006c9c90( a1, 0, 0, 0, a2, 0, a3, a4 );
}
