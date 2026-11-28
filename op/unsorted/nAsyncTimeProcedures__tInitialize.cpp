#include "Switch/AsyncProcedure.h"

namespace nAsyncTimeProcedures
{

	// Name from the exe's RTTI (.?AVtInitialize@nAsyncTimeProcedures@@).
	class tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tInitialize();
	protected:
		int32 field_44;
		tSmartPtr<tObject_005d3679> field_48;
	};

};

using namespace nAsyncTimeProcedures;

// FUNCTION: STARFLEETOP 0x005c5a05
// FUNCTION: STARFLEETOP 0x005c5a21
tInitialize::~tInitialize()
{
}
