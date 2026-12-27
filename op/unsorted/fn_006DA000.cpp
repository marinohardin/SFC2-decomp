// Unit:      unsorted/fn_006DA000.cpp
// Functions: 0x006da080 to 0x006daf10, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// MATCH-ONLY: here VC6 writes out the epilogue at each return in the first function of the file, and
// shares one in the later ones, as the original's 0x006da080 does. The stream initializer that this
// header defines is compiled before it.
#include <iostream>
#include <string>
#include <string.h>

#define FN_0046DE63_EXPANDED	// MATCH-ONLY: 0x006da080 expands the release in some places and calls it in one
#define FN_006E19B0_OBJECT_STRINGS
#include "unsorted/fn_006e0520_owner.h"
#include "unsorted/fn_006d9a90_object.h"
#include "unsorted/fn_006ef570_block.h"
#include "unsorted/WONAPI__AuthSession.h"

// HYPOTHESIS: the assignment of a session to its counted pointer, which the original expands here.
inline void fn_006da080_assign( fn_006d9a90_ref& ref, WONAPI::AuthSession* session )
{
	if( ref.m00 != session )
	{
		if( ref.m00 )
			static_cast< WONAPI::AuthSession* >( ref.m00 )->fn_0046de63();
		ref.m00 = session ? ( ::InterlockedIncrement( reinterpret_cast< LONG* >( session ) + 1 ), session ) : 0;
	}
}

// MATCH-ONLY: nothing, for 0x006da080, as in 0x006d9b20. VC6 shares its limit on inlining among the
// calls still to come; six more of them after the second check make it call the release of the block
// there and expand it in the later places, as the original does.
inline void fn_006da080_nothing()
{
}

// Takes the last answer apart: a negative number with its texts, or a keyed block that must hold the
// key of the object at +0x08 behind its length; then makes the session, unless the kind is 3.
// HYPOTHESIS: the keyed object's string is one of bytes, by its empty string (0x007b4be4).
// HYPOTHESIS: not exact by the order of two pairs of instructions: the original pushes esi before it
// moves this into ebp, here after, as in 0x006d9b20; and it clears edi before the second call.
// FUNCTION: STARFLEETOP 0x006da080
int fn_006d9a90_object::fn_006da080( fn_006e19b0_object& reader )
{
	short status = reader.fn_006e19c0();
	unsigned short size = reader.fn_006e19c0();
	if( status < 0 )
	{
		for( int i = 0; i < size; ++i )
		{
			std::string text;
			reader.fn_006e1b40( text, 2 );
		}
		return status;
	}
	WONAPI::SmartPtr< fn_006ef570_block > block = field_00->field_18.fn_006ef570( reader.fn_006e1700( size ), size );
	if( !block.get() )
		return 100026;
	if( (unsigned long)block.get()->field_0c < 2 )
		return 100027;
	const char* data = block.get()->data();
	unsigned short length = data[ 0 ] | ( data[ 1 ] << 8 );
	const std::basic_string<unsigned char>& key = reinterpret_cast< const std::basic_string<unsigned char>& >( field_08.m1058 );
	fn_006da080_nothing();
	fn_006da080_nothing();
	fn_006da080_nothing();
	fn_006da080_nothing();
	fn_006da080_nothing();
	fn_006da080_nothing();
	if( length > (unsigned long)block.get()->field_0c - 2 || length != key.size() || memcmp( key.c_str(), data + 2, length ) != 0 )
		return 100028;
	unsigned short id = 0;
	if( field_04 == 1 )
		id = reader.fn_006e19c0();
	if( field_04 != 3 )
		fn_006da080_assign( field_2178, new WONAPI::AuthSession( field_04, id, field_10bc, field_2170 ) );
	return 0;
}

// FUNCTION: STARFLEETOP 0x006dae50
bool fn_006e0520_owner::fn_006dae50(int a1)
{
	if (a1 == 0)
		return false;
	fn_006e0530(a1);
	return true;
}
