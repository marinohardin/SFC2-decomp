#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtDisconnectAuthenticatedClient@nAsyncSecurityProcedures@@).
// Only what the destructor needs is declared yet.
namespace nAsyncSecurityProcedures
{
	class tDisconnectAuthenticatedClient : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tDisconnectAuthenticatedClient();
	};
}

using namespace nAsyncSecurityProcedures;

// FUNCTION: STARFLEETOP 0x005cf7b0
// FUNCTION: STARFLEETOP 0x005cf7cc
tDisconnectAuthenticatedClient::~tDisconnectAuthenticatedClient()
{
}
