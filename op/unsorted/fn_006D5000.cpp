// Unit:      unsorted/fn_006D5000.cpp
// Functions: 0x006d5090 to 0x006d5fe0, 15 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define WONAPI_COMPLETIONBASE_EXPANDED
#include "unsorted/WONAPI__ParamCompletion.h"
#include "unsorted/fn_006d3b10_tree.h"
#include "unsorted/fn_006d4b60_owner.h"
#include "unsorted/fn_006dbc40_Value.h"
#include "unsorted/tObject_006e3000_shared.h"

// HYPOTHESIS: the counted pointer to the owner that the completion is made from; its release is a
// call (0x006dbc40).
class fn_006d4b60_argument
{
public:
	fn_006d4b60_argument( fn_006d4b60_owner* object )
	{
		::InterlockedIncrement( reinterpret_cast< LONG* >( object ) + 1 );
		m_00 = object;
	}
	~fn_006d4b60_argument() { reinterpret_cast< fn_006dbc40_Value* >( this )->fn_006dbc40(); }

	fn_006d4b60_owner* m_00;
};

// HYPOTHESIS: called when the first operation ends; the arguments follow from the completion.
void fn_006d4ad0( WONAPI::SmartPtr< WONAPI::AsyncOp > op, WONAPI::SmartPtr< WONAPI::RefCount > owner );

// MATCH-ONLY: the completion's memory, on which its constructor is called as a statement of its
// own, so that the argument's reference ends inside the constructor, as in the original.
class fn_006d5090_completion
{
public:
	typedef WONAPI::ParamCompletion< WONAPI::SmartPtr< WONAPI::AsyncOp >, WONAPI::SmartPtr< WONAPI::RefCount > > iCompletion;

	fn_006d5090_completion( iCompletion::iHandler handler, fn_006d4b60_owner* owner )
	{
		reinterpret_cast< iCompletion* >( this )->iCompletion::ParamCompletion( handler, reinterpret_cast< const WONAPI::SmartPtr< WONAPI::RefCount >& >(
			static_cast< const fn_006d4b60_argument& >( fn_006d4b60_argument( owner ) ) ) );
	}

	char m_00[ sizeof( iCompletion ) ];
};

// Adds an operation to those that wait for the connection, and starts to connect unless that is
// already going on.
// FUNCTION: STARFLEETOP 0x006d5090
void fn_006d4b60_owner::fn_006d5090( int a1, int a2 )
{
	fn_006e0530_lock lock( &field_08 );
	fn_006d4e50();
	tObject_006e3000_shared* waiter = reinterpret_cast< tObject_006e3000_shared* >( a1 );
	if( waiter )
	{
		reinterpret_cast< fn_006d3b10_tree& >( field_20 ).fn_006d2bf0( reinterpret_cast< const unsigned long& >(
			static_cast< const WONAPI::SmartPtr< WONAPI::RefCount >& >(
				WONAPI::SmartPtr< WONAPI::RefCount >( reinterpret_cast< WONAPI::RefCount* >( waiter ) ) ) ) );
		waiter->fn_006e08f0( a2 );
	}
	if( !field_34.m_00 )
	{
		field_34.assign( new fn_006d4b60_operation( this ) );
		reinterpret_cast< fn_006d4b60_ref< fn_0046de63_Object >& >( field_34.m_00->m20 ).assign(
			reinterpret_cast< fn_0046de63_Object* >( new fn_006d5090_completion( fn_006d4ad0, this ) ) );
		field_3c = field_34.m_00->fn_006e07f0( 1, 60000 );
	}
}

// Connects and waits for the result.
// FUNCTION: STARFLEETOP 0x006d5240
int fn_006d4b60_owner::fn_006d5240( int a1 )
{
	fn_006d4b60_ref< fn_006e0520_owner > op;
	op.assign( new fn_006d4b60_operation( this ) );
	field_3c = op.m_00->fn_006e07f0( 2, a1 );
	if( !field_3c )
		fn_006d4ee0();
	return field_3c;
}

// HYPOTHESIS: a global at 0x00c7ed90 of an unnamed 0x1c0-byte class, built by 0x006eed00 from
// the 0x331-byte block of DER-encoded data at 0x00888b10 and a zero, and destroyed by 0x006d56b0.
class fn_006eed00_Object
{
public:
	// MATCH-ONLY: the size and the flag are default arguments so that the global below can be
	// written without a parameter list, the form tools/manifest.py reads; the call is the same.
	fn_006eed00_Object( const unsigned char * data, int size = 0x331, int flag = 0 );
	~fn_006eed00_Object();

	char	pad00[0x1c0];
};

extern const unsigned char g_00888b10[];

// The function that registers the destructor with _atexit follows, outside this claim.
// FUNCTION: STARFLEETOP 0x006d5660
fn_006eed00_Object g_00c7ed90 = g_00888b10;
