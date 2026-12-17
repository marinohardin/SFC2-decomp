#if !defined( nAsyncDatabaseProcedure__tGetNews_h )
#define nAsyncDatabaseProcedure__tGetNews_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; members are those the rebuilt functions use.
class tGetNews : public tAsyncDatabaseProcedure
{
public:
	tGetNews( tAsyncDatabase* pDB );
	virtual ~tGetNews();

protected:
	void fn_00573220( const nDataStore::tBuffer* pBuffer );
};

}

#endif
