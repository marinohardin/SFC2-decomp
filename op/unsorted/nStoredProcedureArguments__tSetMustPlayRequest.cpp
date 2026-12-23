// Unit:      unsorted/nStoredProcedureArguments__tSetMustPlayRequest.cpp
// Functions: 0x00555bcf to 0x00555caa, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/Streamable.h"
#include "Common/Database/DatabaseID.h"

// HYPOTHESIS: the constructor builds a tID at +0x0c; later members are not recovered.
namespace nStoredProcedureArguments { class tSetMustPlayRequest : public nDataStore::tStreamable
	{
	public:
		tSetMustPlayRequest();
		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		nDatabase::tID field_0c;
	};
}

// FUNCTION: STARFLEETOP 0x00555c20
nStoredProcedureArguments::tSetMustPlayRequest::tSetMustPlayRequest()
{
}

// The implicit destructor: the class declares none.
// FUNCTION: STARFLEETOP 0x00555c75 ??1tSetMustPlayRequest@nStoredProcedureArguments@@UAE@XZ
