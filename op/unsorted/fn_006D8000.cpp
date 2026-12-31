// Unit:      unsorted/fn_006D8000.cpp
// Functions: 0x006d8110 to 0x006d8bc0, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#define FN_006EE3D0_RESULT_EXPANDED
#define WONAPI_GETCERTOP_MEMBERS	// MATCH-ONLY: 0x006d8230 is made from the members
#define FN_006DB000_STRING_ERASE_EXPANDED
#include "unsorted/fn_006db000_string.h"	// MATCH-ONLY: 0x006d84e0 calls that copy's members
#include "unsorted/fn_006d4b60_owner.h"

// HYPOTHESIS: the owner is the class of 0x006d58c0, which hands out its object at +0xd8.
// FUNCTION: STARFLEETOP 0x006d8110
WONAPI::GetCertOp::GetCertOp( fn_006d4b60_owner* owner ) :
	WONAPI::ServerRequestOp( reinterpret_cast< fn_006d58c0_owner* >( owner )->fn_006d58c0().get() ),
	field_dc( reinterpret_cast< fn_0046de63_Object* >( owner ) )
{
	field_11c0 = false;
}

// The compiler's own destructors; the constructor above brings the vftable they come with.
// FUNCTION: STARFLEETOP 0x006d8210 ??_GGetCertOp@WONAPI@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x006d8230 ??1GetCertOp@WONAPI@@UAE@XZ

#define TREF_006E15B0_EXPANDED
#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/tObject_006e3240.h"
#include "unsorted/fn_006d5c50_owner.h"
#include "unsorted/fn_006d6780_owner.h"
#include "unsorted/fn_006eee00_owner.h"

class fn_006eed00_Object;
extern fn_006eed00_Object g_00c7ed90;

// HYPOTHESIS: the object 0x006d6780 hands out; only what 0x006d8410 reads is known.
class fn_006d8410_object
{
public:
	char m_00[ 0x10 ];
	fn_0046de63_Object* field_10;	// the list of keys the operation keeps at +0x1194
	char m_14[ 0x1c0 - 0x14 ];
	long field_1c0;
};

// Takes the list of keys from the owner's object, has the owner read its list of blocks and goes on
// with the base's function. Ends at once when the global key has not been read.
// HYPOTHESIS: fn_006eee00_owner is the class of the global, and fn_006d6780_owner and
// fn_006d5c50_owner are both the owner's; the casts call the members where they are claimed.
// FUNCTION: STARFLEETOP 0x006d8410
void WONAPI::GetCertOp::fn_006d8410()
{
	if( !reinterpret_cast< fn_006eee00_owner& >( g_00c7ed90 ).fn_006eee00() )
	{
		reinterpret_cast< fn_006e0520_owner* >( this )->fn_006e0530( 100062 );
		return;
	}
	fn_006d8410_object* object = reinterpret_cast< fn_006d8410_object* >(
		reinterpret_cast< fn_006d6780_owner* >( field_dc.get() )->fn_006d6780().get() );
	field_1194.set( object->field_10 );
	field_1198 = object->field_1c0;
	reinterpret_cast< fn_006d5c50_owner* >( field_dc.get() )->fn_006d5fe0();
	fn_006df6d0();
}

// Goes back to the first step and empties the seed.
// HYPOTHESIS: the cast is to the copy of the library's string whose members the original shares
// between the two kinds of string.
// FUNCTION: STARFLEETOP 0x006d84e0
void WONAPI::GetCertOp::fn_006d84e0()
{
	field_11c4 = 1;
	reinterpret_cast< std::string& >( field_11a0 ).erase();
}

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

#include "unsorted/fn_006ef120_object.h"
// The class that stood here is in the header above; the blank lines keep this unit's line numbers.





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

	char m_00[ 0x18 ];
	bool field_18;	// HYPOTHESIS: whether the keys have arrived
	char m_19[ 0x1c - 0x19 ];
	char m_1c[ 0x28 - 0x1c ];	// the list
	unsigned short field_28;
};

// Makes the request of the second step: a new key for the keyed object, itself keyed by the first of
// the list's keys, and then, run through the keyed object, what the owner asks a certificate for.
// HYPOTHESIS: the casts to tObject_006e3240 are those of 0x006d85d0; the keyed object's string is one
// of bytes, by its empty string (0x007b4be4).
// HYPOTHESIS: not exact by one reference only, as 0x006d85d0: the instructions are the original's, but
// the scorer knows the callee 0x006e33f0 under a library's name as well as under the claimed one.
// The local for the second number is needed: without it the registers differ from there on.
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
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3420( keyed.m00->m0c );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e33b0( (const void*)( keyed.m00 ? keyed.m00->m08 : 0 ),
		keyed.m00 ? keyed.m00->m0c : 0 );

	WONAPI::WriteBuffer inner( 0 );
	reinterpret_cast< tObject_006e3240& >( inner ).FUN_006e33b0( reinterpret_cast< const std::basic_string<unsigned char>& >( field_e0.m1058 ).c_str(), 2 );
	unsigned short number = reinterpret_cast< fn_006d86d0_keys* >( field_1194.get() )->field_28;
	reinterpret_cast< tObject_006e3240& >( inner ).FUN_006e3420( number );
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

// Goes on with whichever of the three steps is due.
// FUNCTION: STARFLEETOP 0x006d8b90
int WONAPI::GetCertOp::fn_006d8b90()
{
	if( !reinterpret_cast< fn_006d86d0_keys* >( field_1194.get() )->field_18 )
		return fn_006d85d0();
	if( field_11c4 == 2 )
		return fn_006d89e0();
	return fn_006d86d0();
}
