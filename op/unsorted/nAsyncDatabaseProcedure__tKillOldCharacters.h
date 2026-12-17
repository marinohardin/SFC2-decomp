#if !defined( nAsyncDatabaseProcedure__tKillOldCharacters_h )
#define nAsyncDatabaseProcedure__tKillOldCharacters_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; members are those the rebuilt functions use.
class tKillOldCharacters : public tAsyncDatabaseProcedure
{
public:
	tKillOldCharacters( tAsyncDatabase* pDB );
	virtual ~tKillOldCharacters();

protected:
	void fn_00563ddf( const nDataStore::tBuffer* pBuffer );
};

}

#endif
