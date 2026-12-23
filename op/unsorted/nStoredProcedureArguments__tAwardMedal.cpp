// Unit:      unsorted/nStoredProcedureArguments__tAwardMedal.cpp
// Functions: 0x00551b05 to 0x00551b9b, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/Streamable.h"
#include "Common/Database/DatabaseID.h"

// HYPOTHESIS: the constructor builds a tID at +0x0c; later members are not recovered.
namespace nStoredProcedureArguments { class tAwardMedal : public nDataStore::tStreamable
	{
	public:
		tAwardMedal();
		virtual ~tAwardMedal();
		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		nDatabase::tID field_0c;
	};
}

// FUNCTION: STARFLEETOP 0x00551b05
nStoredProcedureArguments::tAwardMedal::tAwardMedal()
{
}

// FUNCTION: STARFLEETOP 0x00551b9b
nStoredProcedureArguments::tAwardMedal::~tAwardMedal()
{
}
