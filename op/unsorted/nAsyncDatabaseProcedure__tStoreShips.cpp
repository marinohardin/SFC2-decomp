#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

#include "unsorted/nStoredProcedureArguments__tStoreShipsRequest.h"
#include "unsorted/nSwitch__tResponse.h"
#include "Switch/Switch.h"











namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the class is named by RTTI; the members are the ones its destructor destroys.
class tStoreShips : public tAsyncDatabaseProcedure
{
public:
	virtual ~tStoreShips();
	virtual void vfunction5();

	tSmartPtr<nSwitch::tAddress> m_48;
	nDatabase::tID m_4c;
	nStoredProcedureArguments::tStoreShipsRequest m_5c;
	// HYPOTHESIS: the response to m_5c, held as its base class.
	nSwitch::tResponse* m_94;
};

// FUNCTION: STARFLEETOP 0x0056906b
// FUNCTION: STARFLEETOP 0x00569087
tStoreShips::~tStoreShips()
{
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
