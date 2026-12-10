// Unit:      unsorted/nAsyncShipProcedures__tCreateShips.cpp
#include "Switch/AsyncProcedure.h"
#include "unsorted/nSwitch__tAddress.h"

namespace nStoredProcedureArguments
{

	// HYPOTHESIS: only the destructor is declared; the layout is not recovered.
	class tCreateShipsRequest
	{
	public:
		virtual ~tCreateShipsRequest();
	};

};

// Name from the exe's RTTI.
namespace nAsyncShipProcedures { class tCreateShips : public nSwitch::tAsyncProcedure
{
public:
	virtual ~tCreateShips();

private:
	// HYPOTHESIS: member types and purpose beyond what the destructor releases are not
	// recovered.
	int32 field_44;
	tSmartPtr<nSwitch::tAddress> field_48;
	nStoredProcedureArguments::tCreateShipsRequest field_4c;
}; }

// FUNCTION: STARFLEETOP 0x005873f7
// FUNCTION: STARFLEETOP 0x00587413
nAsyncShipProcedures::tCreateShips::~tCreateShips()
{
}
