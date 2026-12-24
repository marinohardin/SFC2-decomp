// Unit:      unsorted/nAsyncClientMissionProcedures__tDisplayCampaignEvent.cpp
// Functions: 0x005eba54 to 0x005eba54, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tDisplayCampaignEvent.h"

// Name from the exe's RTTI. HYPOTHESIS: the two words before the arguments, and the size.
namespace nAsyncClientMissionProcedures { class tDisplayCampaignEvent : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tDisplayCampaignEvent();

	protected:
		void* field_44;
		void* field_48;
		nStoredProcedureArguments::tDisplayCampaignEvent field_4c;
	};
}

// FUNCTION: STARFLEETOP 0x005eba54
nAsyncClientMissionProcedures::tDisplayCampaignEvent::~tDisplayCampaignEvent()
{
	return;
}
