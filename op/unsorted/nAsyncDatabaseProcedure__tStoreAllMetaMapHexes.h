#if !defined( nAsyncDatabaseProcedure__tStoreAllMetaMapHexes_h )
#define nAsyncDatabaseProcedure__tStoreAllMetaMapHexes_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; members are those the rebuilt functions use.
class tStoreAllMetaMapHexes : public tAsyncDatabaseProcedure
{
public:
	tStoreAllMetaMapHexes( tAsyncDatabase* pDB );
	virtual ~tStoreAllMetaMapHexes();

protected:
	void fn_005669e7( const nDataStore::tBuffer* pBuffer );
};

}

#endif
