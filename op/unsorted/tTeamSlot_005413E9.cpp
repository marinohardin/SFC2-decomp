// Unit:      unsorted/tTeamSlot_005413E9.cpp
// Functions: 0x005413e9 to 0x00541444, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

// MATCH-ONLY: the reads call the out-of-line copies (0x0042a309, 0x00535998).
#define DATASTORE_OUT_OF_LINE_GET
#define DATASTORE_OUT_OF_LINE_READ_INT32U
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/fn_0042b0fd_owner.h"
#include "unsorted/tMissionProfile.h"
#include "unsorted/tTeamSlot.h"

nDataStore::tOutput &fn_0053d6fe( nDataStore::tOutput &output, const fn_0042b0fd_owner &value );

namespace nDataStore
{
// The symbol of 0x0053d754; the slot's vector of tIDs is read through it.
template<> tInput& operator>>( tInput& input, std::vector< tMissionProfile::tMissionInfo >& value );
}

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005413dd _$E19
fn_004bd431_Object g_005413dd_object;

// HYPOTHESIS: the casts; the original calls the unsigned writer (0x00535919) for the three words
// and the unsigned reader (0x00535998) reads them back.
// FUNCTION: STARFLEETOP 0x005413e9
void tTeamSlot::StreamOut( nDataStore::tOutput& output ) const
{
	fn_0053d6fe( output << (int32u)field_0xc << (int32u)field_0x10 << field_0x18 << field_0x1c,
		*(const fn_0042b0fd_owner*)&field_0x2c ) << (int32u)field_0x14;
}

// FUNCTION: STARFLEETOP 0x00541444
void tTeamSlot::StreamIn( nDataStore::tInput& input )
{
	nDataStore::operator>>( input >>(int32u&)field_0xc >> (int32u&)field_0x10 >> field_0x18 >> field_0x1c,
		*(std::vector< tMissionProfile::tMissionInfo >*)&field_0x2c ) >> (int32u&)field_0x14;
}
