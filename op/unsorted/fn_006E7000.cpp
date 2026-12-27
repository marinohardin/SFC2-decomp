// Unit:      unsorted/fn_006E7000.cpp
// Functions: 0x006e7160 to 0x006e7d90, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define XSTRING_OUT_OF_LINE_ERASE	// MATCH-ONLY: erase of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: _Grow of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_TIDY	// MATCH-ONLY: _Tidy of basic_string is called, never emitted here
#define WONAPI_SocketOp_INLINE_CONSTRUCTOR
#include "unsorted/WONAPI__RecvCRMsgOp.h"
#include "unsorted/fn_006deec0_owner.h"
#include "unsorted/fn_006e5cf0_object.h"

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

// MATCH-ONLY: the library header's npos, given its value before 0x006e77a0 uses it: the original has
// the constant -1 there, and VC6 otherwise reads npos from memory. selectany keeps it the shared
// copy the template would give.
template<> __declspec( selectany ) const std::string::size_type std::string::npos = -1;

// MATCH-ONLY: leaves no code. Its call below takes a share of VC6's inline budget, so that the
// string's _Eos stays a call, as in the original; what used that budget is not recovered.
inline int fn_006e77a0_budget( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4];
}

// Takes over the result of another download.
// HYPOTHESIS: not exact: one jump differs. When _Grow gives false the original jumps to the reload of
// this into edi, here just past it; all else is equal. Tried without effect: assign for =, a
// reference parameter, inline accessors, other places and numbers of the budget call.
// FUNCTION: STARFLEETOP 0x006e77a0
void fn_006e5cf0_object::fn_006e77a0( fn_006e5cf0_object* other )
{
	m_ec = other->m_ec;
	m_f8 = other->m_f8;
	m_108 = other->m_108;
	m_10c.set( other->m_10c.mPtr );
	m110 = other->m110;
	m_114 = other->m_114;
	m_120 = other->m_120;
	fn_006e0530( other->m30 );
	fn_006e77a0_budget( &m_108 );
}

// A reply with status 301 or 302 goes its own way.
// FUNCTION: STARFLEETOP 0x006e7ac0
void fn_006e7ac0_object::fn_006e7ac0()
{
	if( m110 == 301 || m110 == 302 )
		fn_006e7910();
	else
		fn_006e7220();
}
