//	nStoredProcedureArguments__tClearPreparedMissionsIDRequest.cpp
//
//	Name from the exe's RTTI (.?AVtClearPreparedMissionsIDRequest@nStoredProcedureArguments@@).
//
// Unit:      unsorted/nStoredProcedureArguments__tClearPreparedMissionsIDRequest.cpp
// Functions: 0x00551c65 to 0x00551cb8, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

// One line, so tools/manifest.py qualifies the class with its namespace.
namespace nStoredProcedureArguments { class tClearPreparedMissionsIDRequest : public nSwitch::tRequestWithResponse
	{
	public:
		tClearPreparedMissionsIDRequest();

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

	protected:
		// HYPOTHESIS: an identifier, from the nDatabase::tID constructed at +0x18.
		nDatabase::tID field_18;
	};

}

// FUNCTION: STARFLEETOP 0x00551c65
nStoredProcedureArguments::tClearPreparedMissionsIDRequest::tClearPreparedMissionsIDRequest()
{
}

// FUNCTION: STARFLEETOP 0x00551c9c ??_GtClearPreparedMissionsIDRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor: the original's stores no vftable, so the class declares none.
// FUNCTION: STARFLEETOP 0x00551cb8 ??1tClearPreparedMissionsIDRequest@nStoredProcedureArguments@@UAE@XZ
