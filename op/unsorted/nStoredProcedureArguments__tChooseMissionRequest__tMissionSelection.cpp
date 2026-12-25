//	nStoredProcedureArguments__tChooseMissionRequest__tMissionSelection.cpp
//
//	Unit:      0x0054fbd9 to 0x0054fd15 (original file unknown).
//
//	MATCH-ONLY: the original calls tOutput's string operator out of line (0x0042a116).
#define DATASTORE_OUT_OF_LINE_WRITE
//	MATCH-ONLY: likewise tInput's string operator (0x0042a397) and tInput::Get (0x0042a309).
#define DATASTORE_OUT_OF_LINE_READ_STRING
#define DATASTORE_OUT_OF_LINE_GET

#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/ChooseMissionRequest.h"

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0054fbd9
tChooseMissionRequest::tMissionSelection::tMissionSelection()
	: field_0c( "" ), field_1c( false )
{
}

// The destructor is the implicit one: it stores no vftable.
// FUNCTION: STARFLEETOP 0x0054fc38 ??_GtMissionSelection@tChooseMissionRequest@nStoredProcedureArguments@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x0054fc54 ??1tMissionSelection@tChooseMissionRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0054fc8b
tChooseMissionRequest::tMissionSelection::tMissionSelection( const std::string& name, bool flag )
	: field_0c( name ), field_1c( flag )
{
}

// FUNCTION: STARFLEETOP 0x0054fceb
void tChooseMissionRequest::tMissionSelection::StreamOut( nDataStore::tOutput& output ) const
{
	output << field_0c << field_1c;
}

// FUNCTION: STARFLEETOP 0x0054fd15
void tChooseMissionRequest::tMissionSelection::StreamIn( nDataStore::tInput& input )
{
	input >> field_0c >> field_1c;
}

// FUNCTION: STARFLEETOP 0x0055021b
tChooseMissionRequest::tMissionSelection::tMissionSelection( const tMissionSelection& other )
	: nDataStore::tStreamable( other ), field_0c( other.field_0c ), field_1c( other.field_1c )
{
}

}
