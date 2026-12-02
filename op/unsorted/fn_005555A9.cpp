#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

// HYPOTHESIS: the class derives from tRequestWithResponse and fn_005555a9 is its override of
// slot 3, which streams the sub-object at +0xc in through the tStreamable input operator.
namespace nStoredProcedureArguments { class tRequestAssignCombatDamagePrestige : public nSwitch::tRequestWithResponse
	{
	public:
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void vfunction3( nDataStore::tInput& input );
	};
}

// FUNCTION: STARFLEETOP 0x005555a9
void nStoredProcedureArguments::tRequestAssignCombatDamagePrestige::vfunction3( nDataStore::tInput& input )
{
	input >> *(nDataStore::tStreamable*)((char*)this + 0xc);
}

// FUNCTION: STARFLEETOP 0x005555bb
void nStoredProcedureArguments::tRequestAssignCombatDamagePrestige::StreamOut( nDataStore::tOutput& output ) const
{
	output << *(const nDataStore::tStreamable*)((const char*)this + 0xc);
}
