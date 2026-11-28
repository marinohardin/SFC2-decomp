#include "Switch/AsyncProcedure.h"

// HYPOTHESIS: the relay the notify initialize procedure is built with; only the virtual its
// slot 4 override calls, slot 7, is known. It returns an address by value, as the map
// initialize procedure's relay does (unsorted/fn_005e5bd7_class.h). Its class name is not
// recovered.
class fn_005cb5ec_class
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

namespace nAsyncNotifyProcedures
{

	// Name from the exe's RTTI (.?AVtInitialize@nAsyncNotifyProcedures@@).
	class tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tInitialize();
		virtual void vfunction5();
	protected:
		int32 field_44;
		fn_005cb5ec_class* fpMyRelay;
		tSmartPtr<tObject_005d3679> field_4c;
	};

};

using namespace nAsyncNotifyProcedures;

// FUNCTION: STARFLEETOP 0x005cb58e
// FUNCTION: STARFLEETOP 0x005cb5aa
tInitialize::~tInitialize()
{
}

// FUNCTION: STARFLEETOP 0x005cb5ec
void tInitialize::vfunction5()
{
	fpMyRelay->vfunction7();
}
