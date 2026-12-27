// Unit:      unsorted/fn_006C9000.cpp
// Functions: 0x006c9980 to 0x006c9f50, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern char g_00c7dffc[];
extern char g_00c7e0fc[];
extern const char g_008884a0[];

// HYPOTHESIS: a callback and its context; the argument types come from the constants 0x006c9c30
// passes.
struct fn_006c9bf0_callback
{
	void (*m0)( int, int, const char*, int, const char*, void* );
	void* m4;
};

class fn_005da4a8_Object;
void fn_006c9c60( int a1, int a2, int a3, int a4 );
// HYPOTHESIS: the code at 0x006c9a40, passed on as a callback; its arguments are not known.
void fn_006c9a40();

// HYPOTHESIS: formats an address with a1 to a3 and requests it; callback and its object go along in
// a block that the code at 0x006c9a40 receives.
// FUNCTION: STARFLEETOP 0x006c99b0
int fn_006c99b0( int a1, const char* a2, int a3, void (*callback)( int, int, int, int, int, fn_005da4a8_Object* ), int a5, fn_005da4a8_Object* object )
{
	fn_006c9bf0_callback* data;
	int result;

	if ( !a2 )
		return 0;
	if ( !callback )
		return 0;
	data = (fn_006c9bf0_callback*) malloc( sizeof( fn_006c9bf0_callback ) );
	if ( !data )
		return 0;
	memset( data, 0, sizeof( fn_006c9bf0_callback ) );
	data->m0 = (void (*)( int, int, const char*, int, const char*, void* )) callback;
	data->m4 = object;
	sprintf( g_00c7e0fc, g_008884a0, a1, a2, a3 );
	// MATCH-ONLY: 0x006c9c60 is claimed with no return value, but its result is used here.
	result = ( (int (*)( int, int, int, int )) fn_006c9c60 )( (int) g_00c7e0fc, a5, (int) fn_006c9a40, (int) data );
	if ( result == -1 && !a5 )
		return 0;
	return 1;
}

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
int fn_006c9c90( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8 );

// FUNCTION: STARFLEETOP 0x006c9c60
void fn_006c9c60( int a1, int a2, int a3, int a4 )
{
	fn_006c9c90( a1, 0, 0, 0, a2, 0, a3, a4 );
}

// HYPOTHESIS: a request, 0xcc bytes or more; only the members 0x006c9c90 uses are known.
struct fn_006c9c90_request
{
	int m00;
	int m04;
	int m08;
	int m0c;
	char* m10;
	char m14[0x10];
	char* m24;
	int m28;
	int m2c;
	int m30;
	int m34;
	int m38;
	int m3c;
	char m40[0x68];
	char ma8[0x20];
	int mc8;
};

fn_006c9c90_request* fn_006c9f50();
int fn_006ca3c0( fn_006c9c90_request* request, void* buffer, int data, int size );
int fn_006ca300( fn_006c9c90_request* request, void* buffer, int size, int increment );
int fn_006c9da0( fn_006c9c90_request* request );
void fn_006ca110( fn_006c9c90_request* request );

// HYPOTHESIS: a1 and a2 are strings, a3 and a4 a buffer and its size; with a5 set the request is run
// to its end here, otherwise its number is returned.
// FUNCTION: STARFLEETOP 0x006c9c90
int fn_006c9c90( int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8 )
{
	fn_006c9c90_request* request;
	int result;

	if ( !a1 || !*(char*) a1 )
		return -1;
	if ( a4 < 0 )
		return -1;
	if ( a3 && !a4 )
		return -1;
	request = fn_006c9f50();
	if ( !request )
		return -1;
	request->m08 = 0;
	request->m10 = _strdup( (char*) a1 );
	if ( !request->m10 )
	{
		fn_006ca110( request );
		return -1;
	}
	if ( a2 && *(char*) a2 )
	{
		request->m24 = _strdup( (char*) a2 );
		if ( !request->m24 )
		{
			fn_006ca110( request );
			return -1;
		}
	}
	request->m2c = a5;
	request->m34 = a6;
	request->m38 = a7;
	request->m3c = a8;
	request->mc8 = ( a3 != 0 );
	if ( request->mc8 )
		result = fn_006ca3c0( request, request->ma8, a3, a4 );
	else
		result = fn_006ca300( request, request->ma8, 0x800, 0x800 );
	if ( !result )
	{
		fn_006ca110( request );
		return -1;
	}
	if ( a5 )
	{
		do
			result = fn_006c9da0( request );
		while ( !result );
		return 0;
	}
	return request->m04;
}
