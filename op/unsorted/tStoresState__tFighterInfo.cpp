//	Unit:      unsorted/tStoresState__tFighterInfo.cpp (original file unknown)
#define DATASTORE_OUT_OF_LINE_READ_STRING
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/Streamable.h"
#include "unsorted/tStoresState.h"

#include "unsorted/tStoresState__tFighterInfo.h"
// The class is in unsorted/tStoresState__tFighterInfo.h; empty lines keep the line numbers.










// FUNCTION: STARFLEETOP 0x004510de
tStoresState::tFighterInfo::tFighterInfo() : m1c( 0 )
{
}

// FUNCTION: STARFLEETOP 0x00451123 ??_GtFighterInfo@tStoresState@@UAEPAXI@Z

// The implicit destructor: the original's stores no vtable, so the class declares none. Its
// deleting destructor 0x00451123 is emitted from it but has no definition to be claimed on.
// FUNCTION: STARFLEETOP 0x0045113f ??1tFighterInfo@tStoresState@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00451176
tStoresState::tFighterInfo::tFighterInfo( const std::string& name, int32u count ) : m0c( name ), m1c( count )
{
}

// FUNCTION: STARFLEETOP 0x004511d6
void tStoresState::tFighterInfo::StreamOut( nDataStore::tOutput& output ) const
{
	output << m0c << m1c;
}

// FUNCTION: STARFLEETOP 0x004511f0
void tStoresState::tFighterInfo::StreamIn( nDataStore::tInput& input )
{
	// HYPOTHESIS: the original calls the signed reader on the unsigned member (or the linker
	// folded the two identical operators).
	input >> m0c >> (int32s&)m1c;
}
