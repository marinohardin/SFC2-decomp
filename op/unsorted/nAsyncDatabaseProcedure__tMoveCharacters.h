#if !defined( nAsyncDatabaseProcedure__tMoveCharacters_h )
#define nAsyncDatabaseProcedure__tMoveCharacters_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; members are those the rebuilt functions use.
class tMoveCharacters : public tAsyncDatabaseProcedure
{
public:
	tMoveCharacters( tAsyncDatabase* pDB );
	virtual ~tMoveCharacters();

protected:
	void fn_00565bd5( const nDataStore::tBuffer* pBuffer );
};

}

#endif
