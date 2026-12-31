// Unit:      unsorted/fn_006C9000.cpp
// Functions: 0x006c9980 to 0x006c9f50, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "unsorted/tGLSurfMgr.h"

// The original's body is a plain return, which the linker shares with other empty functions.
// FUNCTION: STARFLEETOP 0x006c9980
void tGLSurfMgr::mDone()
{
}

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
int fn_006c9a40( int request, int result, char* text, int length, void* param );

void fn_006c6da0( int chat, int result );

// HYPOTHESIS: reports result 1 to the chat when its second word is set.
// FUNCTION: STARFLEETOP 0x006c9990
void fn_006c9990( int* chat )
{
	if ( chat[1] )
		fn_006c6da0( (int) chat, 1 );
}

// HYPOTHESIS: formats an address with a1 to a3 and requests it; callback and its object go along in
// a block that 0x006c9a40 receives.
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

char* fn_006c9b80( char* text, const char* key );
void fn_006c9bf0( fn_006c9bf0_callback* callback, int a2, int a3, const char* a4, int a5, const char* a6 );
int fn_006c9c30( fn_006c9bf0_callback* callback );

// HYPOTHESIS: the request's end: reads the values from the text it received and passes them to the
// callback in param.
// FUNCTION: STARFLEETOP 0x006c9a40
int fn_006c9a40( int request, int result, char* text, int length, void* param )
{
	char* value;
	int lockout;
	int fileId;
	char versionName[256];
	char url[101];

	if ( result != 0 )
		return fn_006c9c30( (fn_006c9bf0_callback*) param );
	value = fn_006c9b80( text, "\\newver\\" );
	if ( !value || !atoi( value ) )
		return fn_006c9c30( (fn_006c9bf0_callback*) param );
	value = fn_006c9b80( text, "\\lockout\\" );
	lockout = value && atoi( value );
	value = fn_006c9b80( text, "\\fpfileid\\" );
	fileId = value ? atoi( value ) : 0;
	value = fn_006c9b80( text, "\\newvername\\" );
	if ( value )
	{
		strncpy( versionName, value, sizeof( versionName ) );
		versionName[sizeof( versionName ) - 1] = 0;
	}
	else
		versionName[0] = 0;
	value = fn_006c9b80( text, "\\dlurl\\" );
	if ( value )
	{
		strncpy( url, value, sizeof( url ) );
		url[sizeof( url ) - 1] = 0;
	}
	else
		url[0] = 0;
	fn_006c9bf0( (fn_006c9bf0_callback*) param, 1, lockout, versionName, fileId, url );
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

// HYPOTHESIS: a request, 0x114 bytes; what most members mean is not known.
struct fn_006c9c90_request
{
	int m00;
	int m04;
	int m08;
	int m0c;
	char* m10;
	int m14;
	int m18;
	short m1c;
	int m20;
	char* m24;
	FILE* m28;
	int m2c;
	int m30;
	int m34;
	int m38;
	int m3c;
	int m40;
	int m44;
	char m48[0x20];
	char m68[0x20];
	char m88[0x20];
	char ma8[0x20];
	int mc8;
	int mcc;
	int md0;
	int md4;
	int md8;
	int mdc;
	int me0;
	int me4;
	int me8;
	int mec;
	int mf0;
	char mf4[0x18];
	int m10c;
	int m110;
};

extern int g_00c7e200;
extern fn_006c9c90_request* g_00c7e204;

fn_006c9c90_request* fn_006c9f50();
int fn_006ca3c0( fn_006c9c90_request* request, void* buffer, int data, int size );
int fn_006ca300( fn_006c9c90_request* request, void* buffer, int size, int increment );
int fn_006c9da0( fn_006c9c90_request* request );
void fn_006ca110( fn_006c9c90_request* request );
int fn_006ca080();
// HYPOTHESIS: the return types are unknown; 0x006c9da0 uses no result of these.
void fn_006c9e90( fn_006c9c90_request* request );
void fn_006ca240( fn_006c9c90_request* request );
void fn_006ca5a0( fn_006c9c90_request* request );
void fn_006ca630( fn_006c9c90_request* request );
void fn_006ca7a0( fn_006c9c90_request* request );
void fn_006caa30( fn_006c9c90_request* request );
void fn_006cab60( fn_006c9c90_request* request );
void fn_006cabc0( fn_006c9c90_request* request );
void fn_006cadf0( fn_006c9c90_request* request );
void fn_006cb380( fn_006c9c90_request* request );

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

// HYPOTHESIS: runs the request's current step and those it leads to; not 0 once it has ended, when
// the request is also released.
// FUNCTION: STARFLEETOP 0x006c9da0
int fn_006c9da0( fn_006c9c90_request* request )
{
	int result;

	if ( request->m10c )
		return 0;
	request->m10c = 1;
	if ( request->m0c == 0 )
		fn_006ca630( request );
	if ( request->m0c == 1 )
		fn_006ca7a0( request );
	if ( request->m0c == 2 )
		fn_006caa30( request );
	if ( request->m0c == 3 )
		fn_006cab60( request );
	if ( request->m0c == 4 )
		fn_006cabc0( request );
	if ( request->m0c == 5 )
		fn_006cadf0( request );
	if ( request->m0c == 6 )
		fn_006cb380( request );
	if ( request->me8 )
		fn_006ca240( request );
	result = request->mdc;
	if ( result )
	{
		fn_006c9e90( request );
		if ( request->m28 )
		{
			fclose( request->m28 );
			request->m28 = 0;
		}
		fn_006ca5a0( request );
		fn_006ca110( request );
	}
	else
		request->m10c = 0;
	return result;
}

// HYPOTHESIS: turns the number in md4 (a status, by its hundreds) into the request's result in m30.
// FUNCTION: STARFLEETOP 0x006c9e90
void fn_006c9e90( fn_006c9c90_request* request )
{
	switch ( request->md4 / 100 )
	{
	case 1:
		return;
	case 2:
		return;
	case 3:
		return;
	case 4:
		switch ( request->md4 )
		{
		case 401:
			request->m30 = 9;
			break;
		case 403:
			request->m30 = 10;
			break;
		case 404:
		case 410:
			request->m30 = 11;
			break;
		default:
			request->m30 = 8;
			break;
		}
		break;
	case 5:
		request->m30 = 12;
		break;
	}
}

// HYPOTHESIS: passes the request's step function to the code at 0x006ca1f0, which calls it with each
// connection; the request and the connection are the same record under two names.
struct fn_006ca080_connection;
void fn_006ca1f0( void (*callback)( fn_006ca080_connection* ) );

// FUNCTION: STARFLEETOP 0x006c9f40
void fn_006c9f40()
{
	// MATCH-ONLY: 0x006c9da0 is claimed with another parameter type and a result.
	fn_006ca1f0( (void (*)( fn_006ca080_connection* )) fn_006c9da0 );
}

// HYPOTHESIS: takes a free request from the array and sets it up with its first three buffers.
// FUNCTION: STARFLEETOP 0x006c9f50
fn_006c9c90_request* fn_006c9f50()
{
	fn_006c9c90_request* request;
	int index;
	int result;

	index = fn_006ca080();
	if ( index == -1 )
		return 0;
	request = &g_00c7e204[index];
	memset( request, 0, sizeof( fn_006c9c90_request ) );
	request->m00 = 1;
	request->m04 = index;
	request->m08 = 0;
	request->m0c = 0;
	request->m10 = 0;
	request->m14 = 0;
	request->m18 = 0;
	request->m1c = 0;
	request->m20 = 0;
	request->m24 = 0;
	request->m28 = 0;
	request->m2c = 0;
	request->m30 = 0;
	request->m34 = 0;
	request->m38 = 0;
	request->m3c = 0;
	request->m40 = -1;
	request->m44 = 0;
	request->mc8 = 0;
	request->mcc = 0;
	request->md0 = 0;
	request->md4 = 0;
	request->md8 = 0;
	request->mdc = 0;
	request->me0 = 0;
	request->me4 = -1;
	request->me8 = 0;
	request->mec = 0;
	request->mf0 = 0;
	request->m10c = 0;
	result = fn_006ca300( request, request->m48, 0x800, 0x1000 );
	if ( result )
		result = fn_006ca300( request, request->m68, 0x200, 0x200 );
	if ( result )
		result = fn_006ca300( request, request->m88, 0x800, 0x800 );
	if ( !result )
	{
		fn_006ca110( request );
		return 0;
	}
	g_00c7e200++;
	return request;
}
