#if !defined( nAsyncDatabaseProcedure__tGetAllMetaMapHexes_h )
#define nAsyncDatabaseProcedure__tGetAllMetaMapHexes_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; members are those the rebuilt functions use.
class tGetAllMetaMapHexes : public tAsyncDatabaseProcedure
{
public:
	tGetAllMetaMapHexes( tAsyncDatabase* pDB );
	virtual ~tGetAllMetaMapHexes();

protected:
	void fn_00564f23( const nDataStore::tBuffer* pBuffer );
};

}

#endif
