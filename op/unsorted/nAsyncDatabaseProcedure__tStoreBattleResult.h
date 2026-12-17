#if !defined( nAsyncDatabaseProcedure__tStoreBattleResult_h )
#define nAsyncDatabaseProcedure__tStoreBattleResult_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; members are those the rebuilt functions use.
class tStoreBattleResult : public tAsyncDatabaseProcedure
{
public:
	tStoreBattleResult( tAsyncDatabase* pDB );
	virtual ~tStoreBattleResult();

protected:
	void fn_00574398( const nDataStore::tBuffer* pBuffer );
};

}

#endif
