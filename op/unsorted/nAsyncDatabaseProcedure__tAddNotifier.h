#if !defined( nAsyncDatabaseProcedure__tAddNotifier_h )
#define nAsyncDatabaseProcedure__tAddNotifier_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the class is named by RTTI; its members are unknown.
class tAddNotifier : public tAsyncDatabaseProcedure
{
public:
	tAddNotifier( tAsyncDatabase* pDB );
	virtual ~tAddNotifier();

protected:
	void fn_00572bbc( const nDataStore::tBuffer* pBuffer );
};

}

#endif
