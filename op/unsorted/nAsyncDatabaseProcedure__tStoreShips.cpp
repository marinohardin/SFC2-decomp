#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

#include "unsorted/nStoredProcedureArguments__tStoreShipsRequest.h"
#include "unsorted/nSwitch__tResponse.h"
#include "Switch/Switch.h"
#include "unsorted/tNotifierAgent.h"
#include "unsorted/nAsyncDatabaseProcedure__tStoreShips.h"










namespace nAsyncDatabaseProcedure
{

// The class is declared in unsorted/nAsyncDatabaseProcedure__tStoreShips.h; empty lines keep
// the line numbers.















// FUNCTION: STARFLEETOP 0x0056906b
// FUNCTION: STARFLEETOP 0x00569087
tStoreShips::~tStoreShips()
{
}

// FUNCTION: STARFLEETOP 0x005692ff
void tStoreShips::fn_005692ff( const nDataStore::tBuffer* pBuffer )
{
	if( m_4c.IsValid() )
	{
		tNotifierAgent agent;
		agent.fn_005cbbaa( m_4c );
	}
	fn_00719050();
}

// FUNCTION: STARFLEETOP 0x00569356
void tStoreShips::vfunction5()
{
	m_94->fn_00716310( 0 );
	nStoredProcedureArguments::tStoreShipsRequest* request = &m_5c;
	field_1c->fn_00714020( request->vfunction8().Get(), request->vfunction9(), m_94 );
	delete m_94;
}

}
