// Unit:      unsorted/nStoredProcedureArguments__tAllMetaMapHexesStore.cpp
// Functions: 0x0054b29a to 0x0054b396, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "Common/SmartPtr.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tAddress.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/tMetaMapHex.h"

namespace nDataStore
{
	tInput& operator>>( tInput& input, std::vector<tMetaMapHex>& hexes );
	tOutput& operator<<( tOutput& output, const std::vector<tMetaMapHex>& hexes );
};

namespace nStoredProcedureArguments
{

	// HYPOTHESIS: RTTI names the class; the constructor zeroes a vector at +0x18, which the
	// stream functions (0x0054b377, 0x0054b396) read and write as a vector of tMetaMapHex.
	class tAllMetaMapHexesStore : public nSwitch::tRequestWithResponse
	{
	public:
		class tAllMetaMapHexesStoreResponse;

		tAllMetaMapHexesStore( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 );

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		std::vector<tMetaMapHex> m_18;
	};

};

using namespace nStoredProcedureArguments;

// FUNCTION: STARFLEETOP 0x0054b311
tAllMetaMapHexesStore::tAllMetaMapHexesStore( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 )
	: tRequestWithResponse( replyAddress, param_2 )
{
}

// FUNCTION: STARFLEETOP 0x0054b377
void tAllMetaMapHexesStore::StreamIn( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	input >> m_18;
}

// FUNCTION: STARFLEETOP 0x0054b396
void tAllMetaMapHexesStore::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	output << m_18;
}
