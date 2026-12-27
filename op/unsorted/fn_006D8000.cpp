// Unit:      unsorted/fn_006D8000.cpp
// Functions: 0x006d8110 to 0x006d8bc0, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define FN_006EE3D0_RESULT_EXPANDED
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

#include "unsorted/fn_006d5c50_owner.h"

// HYPOTHESIS: a key that turns bytes into a new block; only this function is known.
class fn_006ef120_object
{
public:
	fn_006ee3d0_result fn_006ef120( const unsigned char* data, unsigned int size );
};

// HYPOTHESIS: the node of a list of those keys.
struct fn_006d86d0_node
{
	fn_006d86d0_node* _Next;
	fn_006d86d0_node* _Prev;
	fn_006ef120_object value;
};

// HYPOTHESIS: what the operation keeps at +0x1194: a list of keys and the number they go by.
class fn_006d86d0_keys
{
public:
	// MATCH-ONLY: the list's begin(), which the original shares with its trees (0x006dc5c0); called
	// through a pointer to the member, or VC6 expands it.
	fn_006ef120_object& front()
	{
		typedef fn_006dc5c0_tree::iterator (fn_006dc5c0_tree::*iBegin)();
		typedef fn_006d86d0_node** (fn_006dc5c0_tree::*iBeginAt)( fn_006d86d0_node** );
		iBeginAt begin = reinterpret_cast< iBeginAt >( static_cast< iBegin >( &fn_006dc5c0_tree::begin ) );
		fn_006d86d0_node* first;
		return ( *( reinterpret_cast< fn_006dc5c0_tree* >( m_1c )->*begin )( &first ) )->value;
	}

	char m_00[ 0x1c ];
	char m_1c[ 0x28 - 0x1c ];	// the list
	unsigned short field_28;
};

// Makes the request of the second step: a new key for the keyed object, itself keyed by the first of
// the list's keys, and then, run through the keyed object, what the owner asks a certificate for.
// HYPOTHESIS: the casts to tObject_006e3240 are those of 0x006d85d0; the keyed object's string is one
// of bytes, by its empty string (0x007b4be4).
// HYPOTHESIS: not exact in three places: the original pushes edi before it moves this into esi, here
// after; it takes the buffer's address once, before the jump on the empty result, here on both sides;
// and it reads the first length as a word. The callee 0x006e33f0 has two names, as in 0x006d85d0.
// FUNCTION: STARFLEETOP 0x006d86d0
int WONAPI::GetCertOp::fn_006d86d0()
{
	WONAPI::WriteBuffer buffer( 4 );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e33f0( 5 );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3420( 12 );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3420( 3 );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3420( reinterpret_cast< fn_006d86d0_keys* >( field_1194.get() )->field_28 );
	fn_006ef120_object& key = reinterpret_cast< fn_006d86d0_keys* >( field_1194.get() )->front();
	field_e0.fn_006eead0( 8 );
	fn_006ee3d0_result keyed = key.fn_006ef120( reinterpret_cast< const std::basic_string<unsigned char>& >( field_e0.m1058 ).c_str(),
		reinterpret_cast< const std::basic_string<unsigned char>& >( field_e0.m1058 ).size() );
	if( !keyed.m00 )
		return 100057;
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3420( keyed.m00 ? keyed.m00->m0c : 0 );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e33b0( (const void*)( keyed.m00 ? keyed.m00->m08 : 0 ),
		keyed.m00 ? keyed.m00->m0c : 0 );

	WONAPI::WriteBuffer inner( 0 );
	reinterpret_cast< tObject_006e3240& >( inner ).FUN_006e33b0( reinterpret_cast< const std::basic_string<unsigned char>& >( field_e0.m1058 ).c_str(), 2 );
	reinterpret_cast< tObject_006e3240& >( inner ).FUN_006e3420( reinterpret_cast< fn_006d86d0_keys* >( field_1194.get() )->field_28 );
	unsigned long flags = 14;
	if( field_11c0 )
		flags = 15;
	reinterpret_cast< tObject_006e3240& >( inner ).FUN_006e3430( flags );
	reinterpret_cast< tObject_006e3240& >( inner ).FUN_006e34c0( reinterpret_cast< fn_006d5c50_owner* >( field_dc.get() )->field_60, 2 );
	reinterpret_cast< tObject_006e3240& >( inner ).FUN_006e34c0( reinterpret_cast< fn_006d5c50_owner* >( field_dc.get() )->field_70, 2 );
	reinterpret_cast< tObject_006e3240& >( inner ).FUN_006e34c0( field_11b0, 2 );
	reinterpret_cast< fn_006d5c50_owner* >( field_dc.get() )->fn_006d5c50( reinterpret_cast< tObject_006e3240& >( inner ) );

	fn_006ee3d0_result result = field_e0.fn_006ee3d0( (long)reinterpret_cast< tObject_006e3240& >( inner ).m10,
		reinterpret_cast< tObject_006e3240& >( inner ).m0c );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3420( result.m00 ? result.m00->m0c : 0 );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e33b0( (const void*)( result.m00 ? result.m00->m08 : 0 ),
		result.m00 ? result.m00->m0c : 0 );
	field_d4.set( reinterpret_cast< fn_0046de63_Object* >(
		reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3570().mPtr ) );
	field_11c4 = 2;
	return 100054;
}

#include "unsorted/fn_006d5a60_owner.h"

// Makes the request of the third step: what the owner writes for its entries under the seed the
// answer to the second step brought, run through the keyed object.
// HYPOTHESIS: the casts are those of 0x006d86d0.
// HYPOTHESIS: not exact by one reference only, as 0x006d85d0: the instructions are the original's, but
// the scorer knows the callee 0x006e33f0 under a library's name as well as under the claimed one.
// FUNCTION: STARFLEETOP 0x006d89e0
int WONAPI::GetCertOp::fn_006d89e0()
{
	WONAPI::WriteBuffer buffer( 4 );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e33f0( 5 );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3420( 12 );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3420( 5 );

	WONAPI::WriteBuffer inner( 0 );
	reinterpret_cast< fn_006d5a60_owner* >( field_dc.get() )->fn_006d5a60( reinterpret_cast< tObject_006e3240& >( inner ),
		reinterpret_cast< const std::basic_string<unsigned char>& >( field_11a0 ) );

	fn_006ee3d0_result result = field_e0.fn_006ee3d0( (long)reinterpret_cast< tObject_006e3240& >( inner ).m10,
		reinterpret_cast< tObject_006e3240& >( inner ).m0c );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3420( result.m00 ? result.m00->m0c : 0 );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e33b0( (const void*)( result.m00 ? result.m00->m08 : 0 ),
		result.m00 ? result.m00->m0c : 0 );
	field_d4.set( reinterpret_cast< fn_0046de63_Object* >(
		reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3570().mPtr ) );
	return 100054;
}
