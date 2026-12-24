//	nAsyncDatabaseProcedure__tStoreShips.h
//
//	The procedure that stores ships (RTTI). The constructor is 0x00568f83, the destructor
//	0x00569087.
//
#if !defined( nAsyncDatabaseProcedure__tStoreShips_h )
#define nAsyncDatabaseProcedure__tStoreShips_h

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nStoredProcedureArguments__tStoreShipsRequest.h"
#include "unsorted/nSwitch__tResponse.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the class is named by RTTI; the members are the ones its destructor destroys.
class tStoreShips : public tAsyncDatabaseProcedure
{
public:
	tStoreShips( tAsyncDatabase* pAsyncDatabase );
	virtual ~tStoreShips();
	virtual void vfunction5();

	// Callbacks 8 and 9, registered by the constructor through tAsyncProcedure::fn_00718f10.
	void fn_005690e4( const nDataStore::tBuffer* pBuffer );
	void fn_005692ff( const nDataStore::tBuffer* pBuffer );

	// The address of the character relay.
	tSmartPtr<nSwitch::tAddress> m_48;
	nDatabase::tID m_4c;
	nStoredProcedureArguments::tStoreShipsRequest m_5c;
	// HYPOTHESIS: the response to m_5c, held as its base class.
	nSwitch::tResponse* m_94;
};

}

#endif
