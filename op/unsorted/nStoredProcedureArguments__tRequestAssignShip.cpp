//	nStoredProcedureArguments__tRequestAssignShip.cpp
//
//	Name from the exe's RTTI (.?AVtRequestAssignShip@nStoredProcedureArguments@@).
//
// Unit:      unsorted/nStoredProcedureArguments__tRequestAssignShip.cpp
// Functions: 0x00559af2 to 0x00559c65, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

// One line, so tools/manifest.py qualifies the class with its namespace.
namespace nStoredProcedureArguments { class tRequestAssignShip : public nSwitch::tRequestWithResponse
	{
	public:
		tRequestAssignShip();
		virtual ~tRequestAssignShip();

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

	protected:
		// HYPOTHESIS: an identifier, from the nDatabase::tID constructed at +0x18.
		nDatabase::tID field_18;
	};

}

// FUNCTION: STARFLEETOP 0x00559af2
nStoredProcedureArguments::tRequestAssignShip::tRequestAssignShip()
{
}

// FUNCTION: STARFLEETOP 0x00559bd4
nStoredProcedureArguments::tRequestAssignShip::~tRequestAssignShip()
{
}
