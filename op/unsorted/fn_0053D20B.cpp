// Unit:      unsorted/fn_0053D20B.cpp
// Functions: 0x0053d20b to 0x0053d342, 3 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>
#include <string>
#include <vector>

#include "Common/BaseTypes.h"
#include "Common/DataStore/Streamable.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/tShip.h"
#include "unsorted/tMissionCompleteResults.h"

// The assignment of the ships is claimed on its specialization in fn_0045D000.cpp.
template<>
std::vector< tShip >& std::vector< tShip >::operator=( const std::vector< tShip >& _X );

// MATCH-ONLY: the vector's copy constructor is the library's, written out in the unit that holds
// its copy (0x00427bb2); declared here so that it is called, not inlined.
template<>
std::vector< tShip >::vector( const std::vector< tShip >& _X );

#include "unsorted/tTeamMissionCompleteResults.h"
// The class is in unsorted/tTeamMissionCompleteResults.h; empty lines keep the line numbers.





















// The destructor wrapper registered below, claimed in tListBox_News.cpp.
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431;
// no code names the object or its class.
// FUNCTION: STARFLEETOP 0x0053d1ff
void fn_0053d1ff()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: tObject_0053d20b is tTeamMissionCompleteResults; this is its compiler-made
// memberwise assignment, written out.
// FUNCTION: STARFLEETOP 0x0053d20b
tObject_0053d20b& tObject_0053d20b::operator=( const tObject_0053d20b& other )
{
	tTeamMissionCompleteResults* to = reinterpret_cast<tTeamMissionCompleteResults*>( this );
	const tTeamMissionCompleteResults& from = reinterpret_cast<const tTeamMissionCompleteResults&>( other );
	static_cast<nDataStore::tStreamable&>( *to ) = from;
	to->field_0xc = from.field_0xc;
	to->field_0x10 = from.field_0x10;
	to->field_0x20 = from.field_0x20;
	to->field_0x30 = from.field_0x30;
	to->field_0x34 = from.field_0x34;
	to->field_0x38 = from.field_0x38;
	// MATCH-ONLY: operator= would push npos from memory; the original pushes the constant.
	to->field_0x3c.assign( from.field_0x3c, 0, -1 );
	to->field_0x4c = from.field_0x4c;
	to->field_0x50 = from.field_0x50;
	to->field_0x54 = from.field_0x54;
	return *this;
}

// HYPOTHESIS: the compiler's implicit memberwise copy constructor, written out.
// FUNCTION: STARFLEETOP 0x0053d27e
tTeamMissionCompleteResults::tTeamMissionCompleteResults( const tTeamMissionCompleteResults& source )
	: nDataStore::tStreamable( source ),
	  field_0xc( source.field_0xc ),
	  field_0x10( source.field_0x10 ),
	  field_0x20( source.field_0x20 ),
	  field_0x30( source.field_0x30 ),
	  field_0x34( source.field_0x34 ),
	  field_0x38( source.field_0x38 ),
	  field_0x3c( source.field_0x3c ),
	  field_0x4c( source.field_0x4c ),
	  field_0x50( source.field_0x50 ),
	  field_0x54( source.field_0x54 )
{
}
