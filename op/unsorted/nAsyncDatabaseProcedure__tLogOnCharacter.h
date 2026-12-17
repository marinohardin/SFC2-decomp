#if !defined( nAsyncDatabaseProcedure__tLogOnCharacter_h )
#define nAsyncDatabaseProcedure__tLogOnCharacter_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; members are those the rebuilt functions use.
class tLogOnCharacter : public tAsyncDatabaseProcedure
{
public:
	tLogOnCharacter( tAsyncDatabase* pDB );
	virtual ~tLogOnCharacter();

protected:
	void fn_00564356( const nDataStore::tBuffer* pBuffer );
};

}

#endif
