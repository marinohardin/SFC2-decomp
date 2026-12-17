#if !defined( nAsyncDatabaseProcedure__tGetShipsForUpdate_h )
#define nAsyncDatabaseProcedure__tGetShipsForUpdate_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; members are those the rebuilt functions use.
class tGetShipsForUpdate : public tAsyncDatabaseProcedure
{
public:
	tGetShipsForUpdate( tAsyncDatabase* pDB );
	virtual ~tGetShipsForUpdate();

protected:
	void fn_00567f57( const nDataStore::tBuffer* pBuffer );
};

}

#endif
