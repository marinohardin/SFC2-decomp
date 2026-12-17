#if !defined( nAsyncDatabaseProcedure__tKillNews_h )
#define nAsyncDatabaseProcedure__tKillNews_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; members are those the rebuilt functions use.
class tKillNews : public tAsyncDatabaseProcedure
{
public:
	tKillNews( tAsyncDatabase* pDB );
	virtual ~tKillNews();

protected:
	void fn_00573737( const nDataStore::tBuffer* pBuffer );
};

}

#endif
