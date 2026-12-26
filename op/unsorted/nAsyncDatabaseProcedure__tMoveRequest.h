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

	nStoredProcedureArguments::tMetaMapMoveRequest m_48;
	// HYPOTHESIS: 0x00566837 gives the response this value, or 2 when it is zero.
	int32 m_88;
	// HYPOTHESIS: a flag; when it is set 0x00566837 hands m_90 to the database's vfunction58.
	bool m_8c;
	tServCharacter m_90;
	// HYPOTHESIS: the third value of the response 0x00566837 sends.
	int32 m_1f0;

protected:
	// HYPOTHESIS: the callback the constructor registers for message 0x2f; the parameter is the
	// one every tAsyncProcedure callback takes.
	void fn_005662ec( const nDataStore::tBuffer* pBuffer );
};

}

#endif
