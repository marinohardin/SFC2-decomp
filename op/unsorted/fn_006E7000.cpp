// Unit:      unsorted/fn_006E7000.cpp
// Functions: 0x006e7160 to 0x006e7d90, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define WONAPI_SocketOp_INLINE_CONSTRUCTOR
#include "unsorted/WONAPI__RecvCRMsgOp.h"
#include "unsorted/fn_006deec0_owner.h"

// Queues a receive operation on the socket.
// HYPOTHESIS: not exact: the original pushes the size for new before it copies this to ebp, here
// the copy comes first; all else is equal. Tried without effect: an inline helper for the two
// calls, other types and orders of the locals.
// FUNCTION: STARFLEETOP 0x006e7160
void fn_006deec0_owner::fn_006e7160(int a1)
{
	WONAPI::RecvCRMsgOp* op = new WONAPI::RecvCRMsgOp( 0 );
	fn_006d0110_owner* target = m_80;
	target->fn_006d0110(fn_006e13f0(reinterpret_cast< int >( op ), a1), -1);
}

// HYPOTHESIS: a download with the status of its reply at +0x110; the class is not known.
class fn_006e7ac0_object
{
public:
	void fn_006e7220();
	void fn_006e7910();
	void fn_006e7ac0();

	char m_00[0x110];
	int m110;
};

// A reply with status 301 or 302 goes its own way.
// FUNCTION: STARFLEETOP 0x006e7ac0
void fn_006e7ac0_object::fn_006e7ac0()
{
	if( m110 == 301 || m110 == 302 )
		fn_006e7910();
	else
		fn_006e7220();
}
