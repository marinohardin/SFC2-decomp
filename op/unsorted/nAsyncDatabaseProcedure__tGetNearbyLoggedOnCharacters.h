#if !defined( nAsyncDatabaseProcedure__tGetNearbyLoggedOnCharacters_h )
#define nAsyncDatabaseProcedure__tGetNearbyLoggedOnCharacters_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; members are those the rebuilt functions use.
class tGetNearbyLoggedOnCharacters : public tAsyncDatabaseProcedure
{
public:
	tGetNearbyLoggedOnCharacters( tAsyncDatabase* pDB );
	virtual ~tGetNearbyLoggedOnCharacters();

protected:
	void fn_00563335( const nDataStore::tBuffer* pBuffer );
};

}

#endif
