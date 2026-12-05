#include "Switch/AsyncProcedure.h"

namespace nAsyncClientShipProcedures
{

	// Name from the exe's RTTI. Only the destructor is declared; the other members are not
	// recovered yet.
	class tGetShipsResponse : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tGetShipsResponse();
	};

};

using namespace nAsyncClientShipProcedures;

// FUNCTION: STARFLEETOP 0x005f1bdd
// FUNCTION: STARFLEETOP 0x005f1bf9
tGetShipsResponse::~tGetShipsResponse()
{
}
