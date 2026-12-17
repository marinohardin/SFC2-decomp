#if !defined( nAsyncDatabaseProcedure__tAddNews_h )
#define nAsyncDatabaseProcedure__tAddNews_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; members are those the rebuilt functions use.
class tAddNews : public tAsyncDatabaseProcedure
{
public:
	tAddNews( tAsyncDatabase* pDB );
	virtual ~tAddNews();

protected:
	void fn_0057300b( const nDataStore::tBuffer* pBuffer );
};

}

#endif
