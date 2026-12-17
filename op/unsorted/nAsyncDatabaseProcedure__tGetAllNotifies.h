#if !defined( nAsyncDatabaseProcedure__tGetAllNotifies_h )
#define nAsyncDatabaseProcedure__tGetAllNotifies_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; members are those the rebuilt functions use.
class tGetAllNotifies : public tAsyncDatabaseProcedure
{
public:
	tGetAllNotifies( tAsyncDatabase* pDB );
	virtual ~tGetAllNotifies();

protected:
	void fn_00572e56( const nDataStore::tBuffer* pBuffer );
};

}

#endif
