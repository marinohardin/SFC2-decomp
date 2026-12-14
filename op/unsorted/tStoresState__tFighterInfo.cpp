//	Unit:      unsorted/tStoresState__tFighterInfo.cpp (original file unknown)
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/Streamable.h"
#include "unsorted/tStoresState.h"

// HYPOTHESIS: RTTI names the class; its three slots are those of nDataStore::tStreamable. The
// member names and types come from the two stream operators StreamOut calls.
class tStoresState::tFighterInfo : public nDataStore::tStreamable
{
public:
	virtual void StreamOut( nDataStore::tOutput& output ) const;

	std::string m0c;
	int32u m1c;
};

// FUNCTION: STARFLEETOP 0x004511d6
void tStoresState::tFighterInfo::StreamOut( nDataStore::tOutput& output ) const
{
	output << m0c << m1c;
}
