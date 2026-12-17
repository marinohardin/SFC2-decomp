#if !defined( nAsyncDatabaseProcedure__tStoreMetaMapDesc_h )
#define nAsyncDatabaseProcedure__tStoreMetaMapDesc_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; members are those the rebuilt functions use.
class tStoreMetaMapDesc : public tAsyncDatabaseProcedure
{
public:
	tStoreMetaMapDesc( tAsyncDatabase* pDB );
	virtual ~tStoreMetaMapDesc();

protected:
	void fn_00566b8f( const nDataStore::tBuffer* pBuffer );
};

}

#endif
