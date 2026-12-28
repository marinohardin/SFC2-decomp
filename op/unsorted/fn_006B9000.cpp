// Unit:      unsorted/fn_006B9000.cpp
// Functions: 0x006b9290 to 0x006b9f20, 17 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <stdlib.h>
#include <string.h>

#include "unsorted/fn_004021d1_Checksum.h"

extern void* g_007b9cb4[];    // a vftable

// FUNCTION: STARFLEETOP 0x006b9b00
fn_004021d1_Checksum::fn_004021d1_Checksum()
{
	m04 = -1;
}

// HYPOTHESIS: only the destructor (0x006b9b40) and its deleting form are known.
class fn_006b9b20_object
{
public:
	void fn_006b9b40();
	fn_006b9b20_object* fn_006b9b20( unsigned int flags );
};

// MATCH-ONLY: stands in for the compiler-generated scalar deleting destructor.
// FUNCTION: STARFLEETOP 0x006b9b20
fn_006b9b20_object* fn_006b9b20_object::fn_006b9b20( unsigned int flags )
{
	fn_006b9b40();
	if ( flags & 1 )
		operator delete( this );
	return this;
}

// MATCH-ONLY: the destructor, written as a member so that 0x006b9b20 calls it by this name.
// FUNCTION: STARFLEETOP 0x006b9b40
void fn_006b9b20_object::fn_006b9b40()
{
	*(void**) this = g_007b9cb4;
}

// HYPOTHESIS: a callback and its context, one of five at +0x190 (0x006b9cb0).
struct fn_006b9cb0_entry
{
	void (*m0)();
	void* m4;
};

// HYPOTHESIS: 0x448 bytes (0x006b9f20); only the members that function sets are known.
struct fn_006b9c80_object
{
	char m000[0x100];
	int m100;
	int m104;
	int m108;
	char m10c[0x84];
	fn_006b9cb0_entry m190[5];
	char m1b8[0x244];
	int m3fc;
	int m400;
	int m404;
	char m408[0x3c];
	int m444;
};

int fn_006b9f20( void* object );
int fn_006ba580( fn_006b9c80_object** handle, char* name );
void fn_006baac0( fn_006b9c80_object** handle, const char* text );
int fn_006bad30( fn_006b9c80_object** handle, const char*, const char*, const char*, int, int, int, void (*callback)(), void* context );

// HYPOTHESIS: what 0x006b9d00 and 0x006b9d90 pass to the callback: two words, both zero there.
struct fn_006b9d00_argument
{
	int m0;
	int m4;
};

typedef void (*fn_006b9d00_callback)( fn_006b9c80_object** handle, fn_006b9d00_argument* argument, void* context );
void fn_006bb790( fn_006b9c80_object** handle, int );

// FUNCTION: STARFLEETOP 0x006b9c40
int fn_006b9c40( void* object )
{
	if ( !object )
		return 2;
	return fn_006b9f20( object );
}

void fn_006ba060( void** handle );

// FUNCTION: STARFLEETOP 0x006b9c60
void fn_006b9c60( void* object )
{
	void** handle = (void**) object;
	if ( handle && *handle )
		fn_006ba060( handle );
}

// HYPOTHESIS: the second argument of 0x006ba580 is a string; only the null pointer is passed here.
// FUNCTION: STARFLEETOP 0x006b9c80
int fn_006b9c80( fn_006b9c80_object** handle )
{
	if ( !handle || !*handle )
		return 2;
	if ( (*handle)->m104 )
		return 0;
	return fn_006ba580( handle, 0 );
}

// FUNCTION: STARFLEETOP 0x006b9cb0
int fn_006b9cb0( void* object, int index, void (*callback)(), void* context )
{
	fn_006b9c80_object** handle = (fn_006b9c80_object**) object;
	fn_006b9c80_object* data;
	if ( handle && ( data = *handle ) != 0 )
	{
		if ( index >= 0 && index < 5 )
		{
			data->m190[index].m0 = callback;
			data->m190[index].m4 = context;
			return 0;
		}
		fn_006baac0( handle, "Invalid func." );
	}
	return 2;
}

// FUNCTION: STARFLEETOP 0x006b9d00
int fn_006b9d00( void* object, const char* nickname, const char* email, const char* password, int a5, int a6, void (*callback)(), void* context )
{
	fn_006b9c80_object** handle = (fn_006b9c80_object**) object;
	if ( !handle || !*handle )
		return 2;
	if ( !callback )
	{
		fn_006baac0( handle, "No callback." );
		return 2;
	}
	if ( (*handle)->m104 )
	{
		fn_006b9d00_argument argument;
		memset( &argument, 0, sizeof( argument ) );
		( (fn_006b9d00_callback) callback )( handle, &argument, context );
		return 0;
	}
	return fn_006bad30( handle, nickname, email, password, a5, 0, a6, callback, context );
}

// FUNCTION: STARFLEETOP 0x006b9d90
int fn_006b9d90( void* object, const char* nickname, const char* email, const char* password, int a5, int a6, void (*callback)(), void* context )
{
	fn_006b9c80_object** handle = (fn_006b9c80_object**) object;
	if ( !handle || !*handle )
		return 2;
	if ( !callback )
	{
		fn_006baac0( handle, "No callback." );
		return 2;
	}
	if ( (*handle)->m104 )
	{
		fn_006b9d00_argument argument;
		memset( &argument, 0, sizeof( argument ) );
		( (fn_006b9d00_callback) callback )( handle, &argument, context );
		return 0;
	}
	return fn_006bad30( handle, nickname, email, password, a5, 1, a6, callback, context );
}

// FUNCTION: STARFLEETOP 0x006b9e20
void fn_006b9e20( void* object )
{
	fn_006b9c80_object** handle = (fn_006b9c80_object**) object;
	if ( handle && *handle && !(*handle)->m104 )
		fn_006bb790( handle, 1 );
}

// HYPOTHESIS: what 0x006b9e50 passes to the callback; the last word is zero there.
struct fn_006b9e50_argument
{
	int m00;
	char m04[0x34];
	int m38;
};

typedef void (*fn_006b9e50_callback)( fn_006b9c80_object** handle, fn_006b9e50_argument* argument, void* context );
int fn_006bbd10( fn_006b9c80_object** handle, const char* email, int, void (*callback)(), void* context );

// FUNCTION: STARFLEETOP 0x006b9e50
int fn_006b9e50( void* object, const char* email, int a3, void (*callback)(), void* context )
{
	fn_006b9c80_object** handle = (fn_006b9c80_object**) object;
	if ( !handle || !*handle )
		return 2;
	if ( !callback )
	{
		fn_006baac0( handle, "No callback." );
		return 2;
	}
	if ( strlen( email ) >= 0x33 )
	{
		fn_006baac0( handle, "Email too long." );
		return 2;
	}
	if ( (*handle)->m104 )
	{
		fn_006b9e50_argument argument;
		memset( &argument, 0, sizeof( argument ) );
		strcpy( argument.m04, email );
		argument.m38 = 0;
		( (fn_006b9e50_callback) callback )( handle, &argument, context );
		return 0;
	}
	return fn_006bbd10( handle, email, a3, callback, context );
}

void LogThreadEvent( char*, long ); typedef void (*fn_006c9980_Message)( fn_006b9c80_object** handle, const char* message );	// MATCH-ONLY: an empty debug print, folded with LogThreadEvent (0x006c9980)

// HYPOTHESIS: the original calls GetTickCount through its import thunk, not the import
// pointer, so it saw a prototype without dllimport.
extern "C" unsigned long __stdcall GetTickCount( void );
int fn_006ba0f0( fn_006b9c80_object** handle );
void fn_006ba060( fn_006b9c80_object** handle );
int fn_006bd130( fn_006b9c80_object** handle );
int fn_006bda10( fn_006b9c80_object** handle );
void fn_006bf560();

// FUNCTION: STARFLEETOP 0x006b9f20
int fn_006b9f20( void* object )
{
	fn_006b9c80_object** handle = (fn_006b9c80_object**) object;
	fn_006b9c80_object* data;
	int result;
	int i;

	*handle = 0;
	data = (fn_006b9c80_object*) malloc( sizeof( fn_006b9c80_object ) );
	if ( !data )
		return 1;
	memset( data, 0, sizeof( fn_006b9c80_object ) );
	data->m000[0] = 0;
	data->m3fc = 0;
	data->m100 = 1;
	data->m104 = 0;
	data->m108 = 0;
	if ( !fn_006bd130( &data ) )
	{
		operator delete( data );
		return 1;
	}
	data->m404 = 0;
	for ( i = 0; i < 5; i++ )
	{
		data->m190[i].m0 = 0;
		data->m190[i].m4 = 0;
	}
	data->m444 = 0;
	( (fn_006c9980_Message) LogThreadEvent )( &data, "\n\n\n\n\n*************\ngpiInitialize\n" );
	result = fn_006ba0f0( &data );
	if ( result )
	{
		fn_006ba060( &data );
		return result;
	}
	fn_006bf560();
	srand( GetTickCount() );
	result = fn_006bda10( &data );
	if ( result )
	{
		fn_006ba060( &data );
		return result;
	}
	*handle = data;
	return 0;
}
