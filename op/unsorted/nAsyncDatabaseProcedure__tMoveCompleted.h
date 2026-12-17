#if !defined( nAsyncDatabaseProcedure__tMoveCompleted_h )
#define nAsyncDatabaseProcedure__tMoveCompleted_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; members are those the rebuilt functions use.
class tMoveCompleted : public tAsyncDatabaseProcedure
{
public:
	tMoveCompleted( tAsyncDatabase* pDB );
	virtual ~tMoveCompleted();

protected:
	void fn_00565d71( const nDataStore::tBuffer* pBuffer );
};

}

#endif
