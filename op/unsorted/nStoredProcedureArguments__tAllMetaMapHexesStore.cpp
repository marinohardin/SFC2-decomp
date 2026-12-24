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
#include "unsorted/fn_0054b3b5_Vec.h"

// MATCH-ONLY: the original destroys the member through 0x0054b3b5, claimed on a stand-in type.
template<> inline std::vector<tMetaMapHex>::~vector()
{
	((fn_0054b3b5_Vec*)this)->fn_0054b3b5();
}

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

		tAllMetaMapHexesStore();
		tAllMetaMapHexesStore( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 );

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		std::vector<tMetaMapHex> m_18;
	};

};

using namespace nStoredProcedureArguments;

// FUNCTION: STARFLEETOP 0x0054b29a
tAllMetaMapHexesStore::tAllMetaMapHexesStore()
{
}

// The implicit destructor; the constructor below makes this unit emit it with the vtable.
// FUNCTION: STARFLEETOP 0x0054b2dc ??1tAllMetaMapHexesStore@nStoredProcedureArguments@@UAE@XZ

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
