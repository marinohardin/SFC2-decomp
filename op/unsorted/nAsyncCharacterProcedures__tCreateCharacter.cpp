// Unit:      unsorted/nAsyncCharacterProcedures__tCreateCharacter.cpp
// Functions: 0x005943cb to 0x005943cb, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include <vector>

#include "unsorted/nAsyncCharacterProcedures__tCreateCharacter.h"
#include "unsorted/fn_0046180d_Vector.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_00571b81_vector.h"
#include "unsorted/fn_00598e8d_owner.h"
#include "unsorted/fn_0059c139_owner.h"

// The copy unsorted/fn_00402000.cpp defines (0x00402d42).
template<> std::vector<std::string>::~vector();

// MATCH-ONLY: calls the string vector's copy constructor by the name its body is claimed under.
template<> inline std::vector<std::string>::vector( const std::vector<std::string>& _X )
{
	( (fn_0046180d_Vector*)this )->fn_0046180d_Vector::fn_0046180d_Vector( (const fn_0046180d_Vector&)_X );
}

// MATCH-ONLY: the library vector's copy constructor, claimed under the other type's name (0x00571b81).
inline fn_005717f7_vector::fn_005717f7_vector( const fn_00571b81_vector& x )
{
	( (fn_00571b81_vector*)this )->fn_00571b81_vector::fn_00571b81_vector( x );
}

// Looks for the settings' name that stands for the given number and returns the value at the same
// place of the second list, or 0.
// HYPOTHESIS: the meaning; fn_00598e8d_owner and fn_0059c139_owner are the placeholder classes of
// the controller and of its settings, whose members at +0x164 and +0x174 are the two lists.
// FUNCTION: STARFLEETOP 0x005943cb
int32 nAsyncCharacterProcedures::tCreateCharacter::fn_005943cb( int32 param_1 )
{
	std::vector<std::string> names( (const std::vector<std::string>&)( (fn_0059c139_owner*)( (fn_00598e8d_owner*)field_48 )->fn_00598e8d() )->fn_0059c3e7() );
	fn_005717f7_vector values( (const fn_00571b81_vector&)( (fn_0059c139_owner*)( (fn_00598e8d_owner*)field_48 )->fn_00598e8d() )->fn_0059c3c7() );
	int32 index = 0;
	for( std::vector<std::string>::iterator i = names.begin(); i != names.end(); ++i, ++index )
	{
		int32 id = fn_0059415a( *i );
		if( param_1 == id )
			return (int32)values.m_first[index];
	}
	return 0;
}
