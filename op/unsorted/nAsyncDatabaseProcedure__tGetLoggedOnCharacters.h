#if !defined( nAsyncDatabaseProcedure__tGetLoggedOnCharacters_h )
#define nAsyncDatabaseProcedure__tGetLoggedOnCharacters_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; members are those the rebuilt functions use.
class tGetLoggedOnCharacters : public tAsyncDatabaseProcedure
{
public:
	tGetLoggedOnCharacters( tAsyncDatabase* pDB );
	virtual ~tGetLoggedOnCharacters();

protected:
	void fn_00563180( const nDataStore::tBuffer* pBuffer );
};

}

#endif
