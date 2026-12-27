//	nAsyncClientPlayerProcedures__tInitialize.h
//
//	The client player initialize procedure. Only what the rebuilt functions need is declared yet.
//
#if !defined( nAsyncClientPlayerProcedures__tInitialize_h )
#define nAsyncClientPlayerProcedures__tInitialize_h

#include "Switch/AsyncProcedure.h"

namespace nSwitch { class tUniqueName; }

// HYPOTHESIS: the relay the client player initialize procedure is built with; only two virtuals
// are known. Slot 7, which the slot 4 override calls, returns an address by value, and slot 8,
// which 0x005fded2 calls, a name by reference, as the map initialize procedure's relay does
// (unsorted/fn_005e5bd7_class.h). Its class name is not recovered.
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
	virtual const nSwitch::tUniqueName& vfunction8();
};

// Name from the exe's RTTI (.?AVtInitialize@nAsyncClientPlayerProcedures@@).
namespace nAsyncClientPlayerProcedures { class tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tInitialize();
		virtual void vfunction5();
	protected:
		fn_005fe093_class* fpMyRelay;

	public:
		// The parameter name is from the validate( relay ) text.
		tInitialize( fn_005fe093_class* relay );
		// HYPOTHESIS: the callbacks for the two messages the constructor registers, 0 and 1.
		void fn_005fded2( const nDataStore::tBuffer* buffer );
		void fn_005fdfe8( const nDataStore::tBuffer* buffer );
	};
}

#endif
