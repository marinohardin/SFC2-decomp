#if !defined( nAsyncDatabaseProcedure__tGetLoggedOnAICharactersAnyForUpdate_h )
#define nAsyncDatabaseProcedure__tGetLoggedOnAICharactersAnyForUpdate_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; members are those the rebuilt functions use.
class tGetLoggedOnAICharactersAnyForUpdate : public tAsyncDatabaseProcedure
{
public:
	tGetLoggedOnAICharactersAnyForUpdate( tAsyncDatabase* pDB );
	virtual ~tGetLoggedOnAICharactersAnyForUpdate();

protected:
	void fn_00562de4( const nDataStore::tBuffer* pBuffer );
};

}

#endif
