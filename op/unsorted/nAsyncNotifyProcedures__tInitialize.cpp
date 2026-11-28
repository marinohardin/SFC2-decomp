#include "Switch/AsyncProcedure.h"

namespace nAsyncNotifyProcedures
{

	// Name from the exe's RTTI (.?AVtInitialize@nAsyncNotifyProcedures@@).
	class tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tInitialize();
	protected:
		int32 field_44;
		int32 field_48;
		tSmartPtr<tObject_005d3679> field_4c;
	};

};

using namespace nAsyncNotifyProcedures;

// FUNCTION: STARFLEETOP 0x005cb58e
// FUNCTION: STARFLEETOP 0x005cb5aa
tInitialize::~tInitialize()
{
}
