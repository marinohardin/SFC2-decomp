#if !defined( nAsyncDatabaseProcedure__tGetCharacters_h )
#define nAsyncDatabaseProcedure__tGetCharacters_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; members are those the rebuilt functions use.
class tGetCharacters : public tAsyncDatabaseProcedure
{
public:
	tGetCharacters( tAsyncDatabase* pDB );
	virtual ~tGetCharacters();

protected:
	void fn_00562199( const nDataStore::tBuffer* pBuffer );
};

}

#endif
