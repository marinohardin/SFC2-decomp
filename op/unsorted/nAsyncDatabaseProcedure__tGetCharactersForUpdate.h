#if !defined( nAsyncDatabaseProcedure__tGetCharactersForUpdate_h )
#define nAsyncDatabaseProcedure__tGetCharactersForUpdate_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; members are those the rebuilt functions use.
class tGetCharactersForUpdate : public tAsyncDatabaseProcedure
{
public:
	tGetCharactersForUpdate( tAsyncDatabase* pDB );
	virtual ~tGetCharactersForUpdate();

protected:
	void fn_005624b5( const nDataStore::tBuffer* pBuffer );
};

}

#endif
