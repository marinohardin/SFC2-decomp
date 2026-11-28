#include "Switch/AsyncProcedure.h"

namespace nAsyncMissionProcedures
{

	// Name from the exe's RTTI (.?AVtInitialize@nAsyncMissionProcedures@@).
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

using namespace nAsyncMissionProcedures;

// FUNCTION: STARFLEETOP 0x0057bcdb
// FUNCTION: STARFLEETOP 0x0057bcf7
tInitialize::~tInitialize()
{
}
