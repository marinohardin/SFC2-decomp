//	nStoredProcedureArguments__tDisplayCampaignEvent.h
//
#if !defined( nStoredProcedureArguments__tDisplayCampaignEvent_h )
#define nStoredProcedureArguments__tDisplayCampaignEvent_h

#include "Common/DataStore/Streamable.h"

// Name from the exe's RTTI.
// HYPOTHESIS: the two members and their types, from what the constructor stores.
namespace nStoredProcedureArguments { class tDisplayCampaignEvent : public nDataStore::tStreamable
	{
	public:
		// Out of line at 0x00550721.
		tDisplayCampaignEvent();
		tDisplayCampaignEvent( long field0C, long field10 );
		virtual ~tDisplayCampaignEvent();

		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );

		long fField0C;
		long fField10;
	};
}

#endif
