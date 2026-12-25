// Unit:      unsorted/fn_00568538.cpp
// Functions: 0x00568538 to 0x00568563, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// The class is declared in unsorted/fn_00568538_object.h; empty lines keep the line numbers.
#include "unsorted/fn_00568538_object.h"

// Defined in unsorted/fn_0053E000.cpp (0x0053e0e7).
template<> std::vector< nDatabase::tID >& std::vector< nDatabase::tID >::operator=( const std::vector< nDatabase::tID >& _X );












// FUNCTION: STARFLEETOP 0x00568538
fn_00568538_object& fn_00568538_object::operator=( const fn_00568538_object& other )
{
	fField04 = other.fField04;
	fField08 = other.fField08;
	fField0c = other.fField0c;
	fField10 = other.fField10;
	return *this;
}
