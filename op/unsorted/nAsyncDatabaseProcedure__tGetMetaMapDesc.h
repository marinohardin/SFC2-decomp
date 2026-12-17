#if !defined( nAsyncDatabaseProcedure__tGetMetaMapDesc_h )
#define nAsyncDatabaseProcedure__tGetMetaMapDesc_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; members are those the rebuilt functions use.
class tGetMetaMapDesc : public tAsyncDatabaseProcedure
{
public:
	tGetMetaMapDesc( tAsyncDatabase* pDB );
	virtual ~tGetMetaMapDesc();

protected:
	void fn_0056517a( const nDataStore::tBuffer* pBuffer );
};

}

#endif
