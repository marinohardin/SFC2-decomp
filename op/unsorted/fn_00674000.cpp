// Unit:      unsorted/fn_00674000.cpp
// Functions: 0x00674070 to 0x00674d90, 19 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/c_00692f60_Error.h"

// HYPOTHESIS: a string with a word beside it; its copy constructor is all that is known.
struct fn_00674070_Entry
{
	fn_00674070_Entry( const fn_00674070_Entry &other );

	tString field_00;
	short field_28;
};

// FUNCTION: STARFLEETOP 0x00674070
fn_00674070_Entry::fn_00674070_Entry( const fn_00674070_Entry &other )
	: field_00( other.field_00 ), field_28( other.field_28 )
{
}

// FUNCTION: STARFLEETOP 0x00674090
void c_00c690d0_Strings::fn_00674090()
{
	tString name( "uq3.txt" );
	fn_00673b20( name, 0 );
}

// FUNCTION: STARFLEETOP 0x006740f0
const tString &c_00c690d0_Strings::fn_006740f0( int id )
{
	static tString sEmpty( g_0083b344 );
	if ( (unsigned int)id > 0 && (unsigned int)id <= m4b4.size() )
		return *m4b4[ id - 1 ];
	return sEmpty;
}
