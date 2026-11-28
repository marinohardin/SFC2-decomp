#include "Switch/AsyncProcedure.h"

// HYPOTHESIS: the relay the client news initialize procedure is built with; only the virtual its
// slot 4 override calls, slot 7, is known. It returns an address by value, as the map
// initialize procedure's relay does (unsorted/fn_005e5bd7_class.h). Its class name is not
// recovered.
class fn_005dcb27_class
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual tSmartPtr<tObject_005d3679> vfunction7();
};

// HYPOTHESIS: the object the slot 4 override calls 0x005dd5a9 on; not recovered.
class fn_005dd5a9_class
{
public:
	void fn_005dd5a9();
};

namespace nAsyncClientNewsProcedures
{

	// Name from the exe's RTTI (.?AVtInitialize@nAsyncClientNewsProcedures@@).
	class tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tInitialize();
		virtual void vfunction5();
	protected:
		fn_005dcb27_class* fpMyRelay;
		fn_005dd5a9_class* field_48;
	};

};

using namespace nAsyncClientNewsProcedures;

// FUNCTION: STARFLEETOP 0x005dca97
// FUNCTION: STARFLEETOP 0x005dcab3
tInitialize::~tInitialize()
{
}

// FUNCTION: STARFLEETOP 0x005dcb27
void tInitialize::vfunction5()
{
	fpMyRelay->vfunction7();
	field_48->fn_005dd5a9();
}
