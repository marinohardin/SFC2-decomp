//	nStoredProcedureArguments__tUpdateShipsRequest.cpp
//
// Unit:      unsorted/nStoredProcedureArguments__tUpdateShipsRequest.cpp
// Functions: 0x0055c741 to 0x0055c830, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "Common/Database/DatabaseObjectUpdate.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

namespace nStoredProcedureArguments
{

	// HYPOTHESIS: the member's type follows the destructor the exe's destructor calls (0x0054d244).
	class tUpdateShipsRequest : public nSwitch::tRequestWithResponse
	{
	public:
		tUpdateShipsRequest();

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		std::vector<nDatabase::tDatabaseObjectUpdate> m_18;
	};

};

// MATCH-ONLY: declared only, so that the destructor is called out of line (0x0054d244).
template<> std::vector<nDatabase::tDatabaseObjectUpdate>::~vector();

using namespace nStoredProcedureArguments;

// FUNCTION: STARFLEETOP 0x0055c741
tUpdateShipsRequest::tUpdateShipsRequest()
{
}

// The implicit destructor, emitted with the vftable the constructor above stores.
// FUNCTION: STARFLEETOP 0x0055c783 ??1tUpdateShipsRequest@nStoredProcedureArguments@@UAE@XZ
