#include <string>
#include "Switch/AsyncProcedure.h"
#include "Common/DataStore/Streamable.h"

#include "unsorted/tVerification.h"
// The class is in unsorted/tVerification.h; empty lines keep the line numbers.













// Name from the exe's RTTI (.?AVtInitialize@nAsyncClientSecurityProcedures@@).
namespace nAsyncClientSecurityProcedures { class tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tInitialize();
	protected:
		int32 field_44;
		tVerification field_48;
		std::string field_46c;
	};
}

using namespace nAsyncClientSecurityProcedures;

// FUNCTION: STARFLEETOP 0x0060657a
// FUNCTION: STARFLEETOP 0x00606596
tInitialize::~tInitialize()
{
}
