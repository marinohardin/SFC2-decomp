// Unit:      unsorted/fn_006D7000.cpp
// Functions: 0x006d7100 to 0x006d7fd0, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <list>
#include <time.h>

#define TREF_006E15B0_EXPANDED
#define FN_006EE3D0_RESULT_EXPANDED
#include "unsorted/fn_006d43f0_object.h"
#include "unsorted/fn_006d4450_object.h"
#include "unsorted/fn_006ed560_object.h"
#include "unsorted/fn_006eedf0_owner.h"
#include "unsorted/tObject_006e3240.h"
#include "unsorted/fn_0046de28_object.h"

// HYPOTHESIS: an object with an expiry, taken from the one at +8 and shortened by +0x1c0, and a
// second one at +0x10; the names, and the class of the member at +0x18 beyond its flag, are unknown.
class fn_006d7360_owner
{
public:
	bool fn_006d7360( int margin );
	int fn_006d7380();
	int fn_006d73b0();

	char	m_00[ 0x8 ];
	fn_006d4450_object*	field_08;
	char	m_0c[ 0x4 ];
	fn_006d4450_object*	field_10;
	char	m_14[ 0x4 ];
	fn_006eedf0_owner	field_18;
	char	m_1b9[ 0x1c0 - 0x18 - sizeof( fn_006eedf0_owner ) ];
	int	field_1c0;
};

// HYPOTHESIS: a list of items that a block is offered to; both sides have a flag at +0x18.
class fn_006d7690_owner
{
public:
	bool fn_006d7690( fn_006d43f0_object* object );

	char	m_00[ 0x18 ];
	bool	field_18;
	std::list<fn_006efb00_object>	field_1c;
};

// FUNCTION: STARFLEETOP 0x006d7380
int fn_006d7360_owner::fn_006d7380()
{
	if( field_10->field_18 && field_08->field_18 && field_18.fn_006eedf0() )
		return 1;
	return 0;
}

// The time left before the expiry, less the margin of +0x1c0; nothing once that has passed.
// HYPOTHESIS: not exact: the original pushes the argument of its first call before it moves this
// into edi; here the two instructions are the other way round.
// FUNCTION: STARFLEETOP 0x006d73b0
int fn_006d7360_owner::fn_006d73b0()
{
	if( fn_006d7360( 0 ) )
		return 0;
	int expires = field_08->field_14;
	return expires - field_1c0 - time( 0 );
}

// FUNCTION: STARFLEETOP 0x006d7690
bool fn_006d7690_owner::fn_006d7690( fn_006d43f0_object* object )
{
	if( field_18 && object->field_18 )
	{
		for( std::list<fn_006efb00_object>::iterator i = field_1c.begin(); i != field_1c.end(); ++i )
		{
			if( object->fn_006d43f0( &*i ) )
				return true;
		}
	}
	return false;
}

// Offers the block, split at the position, to the target.
// HYPOTHESIS: not exact: the original tests the block once for the last two values it computes and
// keeps the others in other registers; here each argument tests it again.
// FUNCTION: STARFLEETOP 0x006d76e0
int fn_006d43f0_object::fn_006d76e0( fn_006efb00_object* target )
{
	if( field_18 )
	{
		if( target->fn_006efb00( data(), used(), current(), left() ) )
			return 1;
	}
	return 0;
}

// HYPOTHESIS: a session that runs its messages through a keyed object. fn_006d5300_item of
// fn_006D5000.cpp has its time of last use at the same place; whether it is that class is not known.
class fn_006d7a50_owner
{
public:
	int fn_006d7a50( tRef_006e15b0& message );

	char	m_00[ 0x8 ];
	int	field_08;	// HYPOTHESIS: the kind: 0 and 3 leave a message as it is, 1 numbers it
	unsigned char	field_0c;	// the size of the length in front of a message
	unsigned short	field_0e;
	char	m_10[ 0x2 ];
	unsigned short	field_12;	// the number of the last message
	fn_006ed560_object	field_14;
	int	field_10c8;	// when it was last used
};

// Replaces a message by its keyed form: the length, the byte 12, for kind 1 the word at +0x0e, and
// what the keyed object makes of the rest, which kind 1 numbers first.
// HYPOTHESIS: WONAPI::WriteBuffer and tObject_006e3240 are one class under two names; the casts
// call the members where they are claimed.
// HYPOTHESIS: not exact: as in 0x006d73b0, the original pushes the argument of its first call before
// it moves this into esi, here after; and the scorer knows the callee 0x006e33f0 under a library's
// name as well as under the claimed one.
// FUNCTION: STARFLEETOP 0x006d7a50
int fn_006d7a50_owner::fn_006d7a50( tRef_006e15b0& message )
{
	field_10c8 = time( 0 );
	if( field_08 == 0 || field_08 == 3 )
		return 0;
	WONAPI::WriteBuffer out( field_0c );
	reinterpret_cast< tObject_006e3240& >( out ).FUN_006e33f0( 12 );
	WONAPI::WriteBuffer numbered( 0 );
	const char* data = (const char*)( message.mPtr ? message.mPtr->m08 : 0 ) + field_0c;
	unsigned short size = ( message.mPtr ? message.mPtr->m0c : 0 ) - field_0c;
	if( field_08 == 1 )
	{
		reinterpret_cast< tObject_006e3240& >( out ).FUN_006e3420( field_0e );
		reinterpret_cast< tObject_006e3240& >( numbered ).FUN_006e3420( ++field_12 );
		reinterpret_cast< tObject_006e3240& >( numbered ).FUN_006e33b0( data, size );
		data = reinterpret_cast< tObject_006e3240& >( numbered ).m10;
		size = reinterpret_cast< tObject_006e3240& >( numbered ).m0c;
	}
	fn_006ee3d0_result result = field_14.fn_006ee3d0( (long)data, size );
	if( !result.m00 )
		return 100068;
	reinterpret_cast< tObject_006e3240& >( out ).FUN_006e33b0( (const void*)result.m00->m08, result.m00->m0c );
	message = reinterpret_cast< tObject_006e3240& >( out ).FUN_006e3570();
	return 0;
}

// FUNCTION: STARFLEETOP 0x006d7fa0
fn_0046de28_object::fn_0046de28_object()
	: m10( 0 ), m14( 0 )
{
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_006d7fc0_owner
{
public:
	void fn_006d7fc0();

	char	pad00[0x14];
	char	m_14;
};

// FUNCTION: STARFLEETOP 0x006d7fc0
void fn_006d7fc0_owner::fn_006d7fc0()
{
	m_14 = 0;
}
