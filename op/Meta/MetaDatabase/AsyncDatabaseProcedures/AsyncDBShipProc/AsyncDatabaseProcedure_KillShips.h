#if !defined( AsyncDatabaseProcedure_KillShips_h )
#define AsyncDatabaseProcedure_KillShips_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"
#include "unsorted/nStoredProcedureArguments__tKillShipsRequest.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; members are those 0x005682b2 uses.
class tKillShips : public tAsyncDatabaseProcedure
{
public:
	tKillShips( tAsyncDatabase* pAsyncDatabase );
	virtual ~tKillShips();

protected:
	// The constructor registers 0x005681ca, 0x005682b2 and 0x00568563 for messages 0xb to 0xd.
	void fn_005681ca( const nDataStore::tBuffer* pBuffer );
	void fn_00568563( const nDataStore::tBuffer* pBuffer );
	void fn_005682b2( const nDataStore::tBuffer* pBuffer );

	nStoredProcedureArguments::tKillShipsRequest fRequest;
	// The constructor (0x0056807b) builds it with a null request.
	nStoredProcedureArguments::tKillShipsRequest::tKillShipsResponse m_80;
};

}

#endif
