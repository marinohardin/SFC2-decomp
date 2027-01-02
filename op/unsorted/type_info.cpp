// Unit:      unsorted/type_info.cpp
// Functions: 0x00735c90 to 0x00735cb9, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/type_info.h"

void fn_0073b130( int lock );
void fn_0073b191( int lock );

// FUNCTION: STARFLEETOP 0x00735cb9
// FUNCTION: STARFLEETOP 0x00735c90
type_info::~type_info()
{
	fn_0073b130( 27 );
	if ( _m_data )
		::operator delete( _m_data );
	fn_0073b191( 27 );
}
