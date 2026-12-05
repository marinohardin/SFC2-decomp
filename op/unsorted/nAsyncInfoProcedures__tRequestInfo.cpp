#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtRequestInfo@nAsyncInfoProcedures@@).
namespace nAsyncInfoProcedures
{
	class tRequestInfo : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tRequestInfo();
	};
}

using namespace nAsyncInfoProcedures;

// FUNCTION: STARFLEETOP 0x005d1575
// FUNCTION: STARFLEETOP 0x005d1591
tRequestInfo::~tRequestInfo()
{
}
