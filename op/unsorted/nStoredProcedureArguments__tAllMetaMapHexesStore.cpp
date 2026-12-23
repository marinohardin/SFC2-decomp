// Unit:      unsorted/nStoredProcedureArguments__tAllMetaMapHexesStore.cpp
// Functions: 0x0054b29a to 0x0054b396, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "Common/SmartPtr.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tAddress.h"

namespace nStoredProcedureArguments
{

	// HYPOTHESIS: RTTI names the class; the constructor zeroes a vector at +0x18, whose element
	// type is not known.
	class tAllMetaMapHexesStore : public nSwitch::tRequestWithResponse
	{
	public:
		class tAllMetaMapHexesStoreResponse;

		tAllMetaMapHexesStore( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 );

		std::vector<long> m_18;
	};

};

using namespace nStoredProcedureArguments;

// FUNCTION: STARFLEETOP 0x0054b311
tAllMetaMapHexesStore::tAllMetaMapHexesStore( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 )
	: tRequestWithResponse( replyAddress, param_2 )
{
}
