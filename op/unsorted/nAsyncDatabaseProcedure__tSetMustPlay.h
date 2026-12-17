#if !defined( nAsyncDatabaseProcedure__tSetMustPlay_h )
#define nAsyncDatabaseProcedure__tSetMustPlay_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; members are those the rebuilt functions use.
class tSetMustPlay : public tAsyncDatabaseProcedure
{
public:
	tSetMustPlay( tAsyncDatabase* pDB );
	virtual ~tSetMustPlay();

protected:
	void fn_00564870( const nDataStore::tBuffer* pBuffer );
};

}

#endif
