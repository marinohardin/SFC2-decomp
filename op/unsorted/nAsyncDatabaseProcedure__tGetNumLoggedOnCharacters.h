#if !defined( nAsyncDatabaseProcedure__tGetNumLoggedOnCharacters_h )
#define nAsyncDatabaseProcedure__tGetNumLoggedOnCharacters_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; members are those the rebuilt functions use.
class tGetNumLoggedOnCharacters : public tAsyncDatabaseProcedure
{
public:
	tGetNumLoggedOnCharacters( tAsyncDatabase* pDB );
	virtual ~tGetNumLoggedOnCharacters();

protected:
	void fn_00563808( const nDataStore::tBuffer* pBuffer );
};

}

#endif
