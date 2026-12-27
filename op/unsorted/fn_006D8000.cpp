// Unit:      unsorted/fn_006D8000.cpp
// Functions: 0x006d8110 to 0x006d8bc0, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_006d4b60_owner.h"

// HYPOTHESIS: the owner is the class of 0x006d58c0, which hands out its object at +0xd8.
// HYPOTHESIS: not exact: the original moves this into esi after it takes the address of the place
// for the returned object; here the move comes before.
// FUNCTION: STARFLEETOP 0x006d8110
WONAPI::GetCertOp::GetCertOp( fn_006d4b60_owner* owner ) :
	WONAPI::ServerRequestOp( reinterpret_cast< fn_006d58c0_owner* >( owner )->fn_006d58c0().get() ),
	field_dc( reinterpret_cast< fn_0046de63_Object* >( owner ) )
{
	field_11c0 = false;
}

#define TREF_006E15B0_EXPANDED
#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/tObject_006e3240.h"

// Makes the request of the first step, a message of three numbers.
// HYPOTHESIS: WONAPI::WriteBuffer and tObject_006e3240 are one class under two names; the casts
// call the members where they are claimed.
// HYPOTHESIS: not exact by one reference only, as 0x006d5a60: the instructions are the original's, but
// the scorer knows the callee 0x006e33f0 under a library's name as well as under the claimed one.
// FUNCTION: STARFLEETOP 0x006d85d0
int WONAPI::GetCertOp::fn_006d85d0()
{
	field_11c4 = 1;
	WONAPI::WriteBuffer buffer( 4 );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e33f0( 5 );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3420( 12 );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3420( 1 );
	field_d4.set( reinterpret_cast< fn_0046de63_Object* >(
		reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3570().mPtr ) );
	return 100054;
}
