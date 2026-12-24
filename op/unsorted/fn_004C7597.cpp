// Unit:      unsorted/fn_004C7597.cpp
// Functions: 0x004c7597 to 0x004c75cc, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tListBox_Select.h"

// HYPOTHESIS: the factory of tListBox_Select.
// FUNCTION: STARFLEETOP 0x004c7597
tListBox_Select* fn_004c7597()
{
	return new tListBox_Select;
}

// MATCH-ONLY: never called; makes VC6 emit the list box colours' operator[] (0x004c75cc,
// unsorted/tListBox_Base.h) out of line.
void fn_004c75cc_use( std::map< int, c_tListBox_Base_Colors > *map )
{
	c_tListBox_Base_Colors &( std::map< int, c_tListBox_Base_Colors >::*index )( const int & ) = &std::map< int, c_tListBox_Base_Colors >::operator[];
	( map->*index )( 0 );
}
