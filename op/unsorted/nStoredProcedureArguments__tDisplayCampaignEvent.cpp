// Unit:      unsorted/nStoredProcedureArguments__tDisplayCampaignEvent.cpp
// Functions: 0x00550721 to 0x0055077d, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/Streamable.h"

// Name from the exe's RTTI.
// HYPOTHESIS: the two members and their types, from what the constructor stores.
namespace nStoredProcedureArguments { class tDisplayCampaignEvent : public nDataStore::tStreamable
	{
	public:
		tDisplayCampaignEvent( long field0C, long field10 );

		long fField0C;
		long fField10;
	};
}

using namespace nStoredProcedureArguments;

// FUNCTION: STARFLEETOP 0x00550759
tDisplayCampaignEvent::tDisplayCampaignEvent( long field0C, long field10 )
	: nDataStore::tStreamable( 0 )
{
	fField0C = field0C;
	fField10 = field10;
}
