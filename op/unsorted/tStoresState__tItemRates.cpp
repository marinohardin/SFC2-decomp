// Unit:      unsorted/tStoresState__tItemRates.cpp
// Functions: 0x0045120b to 0x0045133a, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreOutput.h"

namespace nDataStore
{

// MATCH-ONLY: operator<<( double ) is declared inline in Common/DataStore, so the compiler emits
// its out-of-line copy (0x00451319) only for a use it cannot inline; this pointer is that use.
tOutput& (tOutput::*gEmitOutputDouble)( double ) = &tOutput::operator<<;

// FUNCTION: STARFLEETOP 0x00451319
tOutput& tOutput::operator<<( double value )
{
	Write( (const byte*)&value, sizeof( value ) );

	return *this;
}

}
