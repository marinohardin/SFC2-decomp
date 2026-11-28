//	nAsyncClientPlayerProcedures__tInitialize.h
//
//	The client player initialize procedure. Only what the rebuilt functions need is declared yet.
//
#if !defined( nAsyncClientPlayerProcedures__tInitialize_h )
#define nAsyncClientPlayerProcedures__tInitialize_h

#include "Switch/AsyncProcedure.h"

// HYPOTHESIS: the relay the client player initialize procedure is built with; only the virtual
// its slot 4 override calls, slot 7, is known. It returns an address by value, as the map
// initialize procedure's relay does (unsorted/fn_005e5bd7_class.h). Its class name is not
// recovered.
class fn_005fe093_class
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

namespace nAsyncClientPlayerProcedures
{

	// Name from the exe's RTTI (.?AVtInitialize@nAsyncClientPlayerProcedures@@).
	class tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tInitialize();
		virtual void vfunction5();
	protected:
		fn_005fe093_class* fpMyRelay;
	};

};

#endif
