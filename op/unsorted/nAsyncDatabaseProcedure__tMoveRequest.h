#if !defined( nAsyncDatabaseProcedure__tMoveRequest_h )
#define nAsyncDatabaseProcedure__tMoveRequest_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapMoveRequest.h"
#include "unsorted/tServCharacter.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the class is named by RTTI; the members are the ones its destructor destroys.
class tMoveRequest : public tAsyncDatabaseProcedure
{
public:
	tMoveRequest( tAsyncDatabase* pDB );
	virtual ~tMoveRequest();

	nStoredProcedureArguments::tMetaMapMoveRequest m_48; char m_88[0x8];
	tServCharacter m_90;

protected:
	// HYPOTHESIS: the callback the constructor registers for message 0x2f; the parameter is the
	// one every tAsyncProcedure callback takes.
	void fn_005662ec( const nDataStore::tBuffer* pBuffer );
};

}

#endif
