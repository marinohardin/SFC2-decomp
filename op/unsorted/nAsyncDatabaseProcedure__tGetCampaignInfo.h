#if !defined( nAsyncDatabaseProcedure__tGetCampaignInfo_h )
#define nAsyncDatabaseProcedure__tGetCampaignInfo_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; members are those the rebuilt functions use.
class tGetCampaignInfo : public tAsyncDatabaseProcedure
{
public:
	virtual ~tGetCampaignInfo();

protected:
	void fn_00573cc3( const nDataStore::tBuffer* pBuffer );
};

}

#endif
