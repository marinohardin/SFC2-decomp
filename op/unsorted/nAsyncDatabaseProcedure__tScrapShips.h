#if !defined( nAsyncDatabaseProcedure__tScrapShips_h )
#define nAsyncDatabaseProcedure__tScrapShips_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; members are those the rebuilt functions use.
class tScrapShips : public tAsyncDatabaseProcedure
{
public:
	tScrapShips( tAsyncDatabase* pDB );
	virtual ~tScrapShips();

protected:
	void fn_0056be82( const nDataStore::tBuffer* pBuffer );
};

}

#endif
