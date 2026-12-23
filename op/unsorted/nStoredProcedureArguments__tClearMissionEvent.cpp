// Unit:      unsorted/nStoredProcedureArguments__tClearMissionEvent.cpp
// Functions: 0x00550622 to 0x005506ac, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/Streamable.h"
#include "Common/Database/DatabaseID.h"

// HYPOTHESIS: the constructor builds a tID at +0x0c; later members are not recovered.
namespace nStoredProcedureArguments { class tClearMissionEvent : public nDataStore::tStreamable
	{
	public:
		tClearMissionEvent();
		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		nDatabase::tID field_0c;
	};
}

// FUNCTION: STARFLEETOP 0x00550622
nStoredProcedureArguments::tClearMissionEvent::tClearMissionEvent()
{
}

// The implicit destructor: the class declares none.
// FUNCTION: STARFLEETOP 0x00550677 ??1tClearMissionEvent@nStoredProcedureArguments@@UAE@XZ
