#if !defined( nAsyncDatabaseProcedure__tFindCharacterByLogOn_h )
#define nAsyncDatabaseProcedure__tFindCharacterByLogOn_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; members are those the rebuilt functions use.
class tFindCharacterByLogOn : public tAsyncDatabaseProcedure
{
public:
	tFindCharacterByLogOn( tAsyncDatabase* pDB );
	virtual ~tFindCharacterByLogOn();

protected:
	void fn_00560f46( const nDataStore::tBuffer* pBuffer );
};

}

#endif
