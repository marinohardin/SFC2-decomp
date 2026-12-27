// Unit:      unsorted/fn_006B9000.cpp
// Functions: 0x006b9290 to 0x006b9f20, 17 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <string.h>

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

// HYPOTHESIS: only the word at +0x104 of the object behind the handle is known.
struct fn_006b9c80_object
{
	char m000[0x104];
	int m104;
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

// FUNCTION: STARFLEETOP 0x006b9c40
int fn_006b9c40( void* object )
{
	if ( !object )
		return 2;
	return fn_006b9f20( object );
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
