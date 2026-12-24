// Unit:      unsorted/nStoredProcedureArguments__tKillNewsRequest.cpp
// Functions: 0x0055cc14 to 0x0055cca9, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/Streamable.h"
#include "unsorted/tNewsStory.h"

// HYPOTHESIS: only what the destructor needs is declared: the member at +0x0c.
namespace nStoredProcedureArguments { class tKillNewsRequest : public nDataStore::tStreamable
	{
	public:
		tKillNewsRequest();
		tKillNewsRequest( const tNewsStory::tDetailTime& time );
		virtual ~tKillNewsRequest();

	protected:
		tNewsStory::tDetailTime field_0c;
	};
}

// FUNCTION: STARFLEETOP 0x0055cc14
nStoredProcedureArguments::tKillNewsRequest::tKillNewsRequest()
{
}

// FUNCTION: STARFLEETOP 0x0055cc69
nStoredProcedureArguments::tKillNewsRequest::tKillNewsRequest( const tNewsStory::tDetailTime& time )
	: field_0c( time )
{
}

// FUNCTION: STARFLEETOP 0x0055cca9
nStoredProcedureArguments::tKillNewsRequest::~tKillNewsRequest()
{
}
