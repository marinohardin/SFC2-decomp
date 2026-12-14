//	Unit:      unsorted/tStoresState__tFighterInfo.cpp (original file unknown)
#define DATASTORE_OUT_OF_LINE_READ_STRING
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/Streamable.h"
#include "unsorted/tStoresState.h"

// HYPOTHESIS: RTTI names the class; its three slots are those of nDataStore::tStreamable. The
// member names and types come from the stream operators StreamOut and StreamIn call.
class tStoresState::tFighterInfo : public nDataStore::tStreamable
{
public:
	virtual void StreamOut( nDataStore::tOutput& output ) const;
	virtual void StreamIn( nDataStore::tInput& input );

	std::string m0c;
	int32u m1c;
};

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
