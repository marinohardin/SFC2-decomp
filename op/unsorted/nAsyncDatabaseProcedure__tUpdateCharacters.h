#if !defined( nAsyncDatabaseProcedure__tUpdateCharacters_h )
#define nAsyncDatabaseProcedure__tUpdateCharacters_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; members are those the rebuilt functions use.
class tUpdateCharacters : public tAsyncDatabaseProcedure
{
public:
	tUpdateCharacters( tAsyncDatabase* pDB );
	virtual ~tUpdateCharacters();

protected:
	void fn_00564ce8( const nDataStore::tBuffer* pBuffer );
};

}

#endif
