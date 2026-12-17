#if !defined( nAsyncDatabaseProcedure__tUpdatePoliticalTensionMatrix_h )
#define nAsyncDatabaseProcedure__tUpdatePoliticalTensionMatrix_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; members are those the rebuilt functions use.
class tUpdatePoliticalTensionMatrix : public tAsyncDatabaseProcedure
{
public:
	tUpdatePoliticalTensionMatrix( tAsyncDatabase* pDB );
	virtual ~tUpdatePoliticalTensionMatrix();

protected:
	void fn_00567049( const nDataStore::tBuffer* pBuffer );
};

}

#endif
