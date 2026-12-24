#if !defined( nAsyncDatabaseProcedure__tGetCampaignInfo_h )
#define nAsyncDatabaseProcedure__tGetCampaignInfo_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; members are those the rebuilt functions use.
class tGetCampaignInfo : public tAsyncDatabaseProcedure
{
public:
	// HYPOTHESIS: the second parameter's type; the constructor only stores it.
	tGetCampaignInfo( tAsyncDatabase* pDB, int32 param_2 );
	virtual ~tGetCampaignInfo();

protected:
	void fn_00573cc3( const nDataStore::tBuffer* pBuffer );

	int32 field_48;
};

}

#endif
