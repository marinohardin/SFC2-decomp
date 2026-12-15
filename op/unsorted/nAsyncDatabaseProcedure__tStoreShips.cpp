#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

#include "unsorted/nStoredProcedureArguments__tStoreShipsRequest.h"
// The class is in unsorted/nStoredProcedureArguments__tStoreShipsRequest.h; empty lines keep the line numbers.













namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the class is named by RTTI; the members are the ones its destructor destroys.
class tStoreShips : public tAsyncDatabaseProcedure
{
public:
	virtual ~tStoreShips();

	tSmartPtr<nSwitch::tAddress> m_48;
	nDatabase::tID m_4c;
	nStoredProcedureArguments::tStoreShipsRequest m_5c;
};

// FUNCTION: STARFLEETOP 0x0056906b
// FUNCTION: STARFLEETOP 0x00569087
tStoreShips::~tStoreShips()
{
}

}
