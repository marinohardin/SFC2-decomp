#if !defined( nAsyncDatabaseProcedure__tGetShips_h )
#define nAsyncDatabaseProcedure__tGetShips_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; members are those the rebuilt functions use.
class tGetShips : public tAsyncDatabaseProcedure
{
public:
	tGetShips( tAsyncDatabase* pDB );
	virtual ~tGetShips();

protected:
	void fn_00567d47( const nDataStore::tBuffer* pBuffer );
};

}

#endif
