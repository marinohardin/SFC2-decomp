#if !defined( nAsyncDatabaseProcedure__tUpdateShips_h )
#define nAsyncDatabaseProcedure__tUpdateShips_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; members are those the rebuilt functions use.
class tUpdateShips : public tAsyncDatabaseProcedure
{
public:
	tUpdateShips( tAsyncDatabase* pDB );
	virtual ~tUpdateShips();

protected:
	void fn_0056a76e( const nDataStore::tBuffer* pBuffer );
};

}

#endif
