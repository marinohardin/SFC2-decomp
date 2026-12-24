//	nAsyncClientMissionProcedures__tDisplayCampaignEvent.h
//
#if !defined( nAsyncClientMissionProcedures__tDisplayCampaignEvent_h )
#define nAsyncClientMissionProcedures__tDisplayCampaignEvent_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tDisplayCampaignEvent.h"

// Name from the exe's RTTI. HYPOTHESIS: the two words before the arguments, and the size.
namespace nAsyncClientMissionProcedures { class tDisplayCampaignEvent : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: two pointers, as for the sibling procedures; their types are not recovered.
		tDisplayCampaignEvent( void* param_1, void* param_2 );
		virtual ~tDisplayCampaignEvent();

		// The callback the constructor registers (0x005eba8f).
		void fn_005eba8f( const nDataStore::tBuffer* pBuffer );

	protected:
		void* field_44;
		void* field_48;
		nStoredProcedureArguments::tDisplayCampaignEvent field_4c;
	};
}

#endif
