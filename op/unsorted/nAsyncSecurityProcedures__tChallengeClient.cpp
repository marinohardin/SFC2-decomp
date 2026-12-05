#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtChallengeClient@nAsyncSecurityProcedures@@). Only what the
// destructor needs is declared yet.
namespace nAsyncSecurityProcedures
{
	class tChallengeClient : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tChallengeClient();
	};
}

using namespace nAsyncSecurityProcedures;

// FUNCTION: STARFLEETOP 0x005cf572
// FUNCTION: STARFLEETOP 0x005cf58e
tChallengeClient::~tChallengeClient()
{
}
