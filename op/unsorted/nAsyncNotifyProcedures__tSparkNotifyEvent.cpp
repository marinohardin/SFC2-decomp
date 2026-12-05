#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtSparkNotifyEvent@nAsyncNotifyProcedures@@).
namespace nAsyncNotifyProcedures
{

	class tSparkNotifyEvent : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tSparkNotifyEvent();
	};

}

using namespace nAsyncNotifyProcedures;

// FUNCTION: STARFLEETOP 0x005cb8ab
// FUNCTION: STARFLEETOP 0x005cb8c7
tSparkNotifyEvent::~tSparkNotifyEvent()
{
}
