// Unit:      unsorted/fn_006D7000.cpp
// Functions: 0x006d7100 to 0x006d7fd0, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <list>
#include <time.h>

#include "unsorted/fn_006d43f0_object.h"
#include "unsorted/fn_006d4450_object.h"
#include "unsorted/fn_006eedf0_owner.h"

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
