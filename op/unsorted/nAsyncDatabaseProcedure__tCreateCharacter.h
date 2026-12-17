#if !defined( nAsyncDatabaseProcedure__tCreateCharacter_h )
#define nAsyncDatabaseProcedure__tCreateCharacter_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; members are those the rebuilt functions use.
class tCreateCharacter : public tAsyncDatabaseProcedure
{
public:
	tCreateCharacter( tAsyncDatabase* pDB );
	virtual ~tCreateCharacter();

protected:
	void fn_005609ee( const nDataStore::tBuffer* pBuffer );
};

}

#endif
