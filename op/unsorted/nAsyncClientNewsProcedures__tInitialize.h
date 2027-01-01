//	nAsyncClientNewsProcedures__tInitialize.h
//
//	The client news initialize procedure. Only what the rebuilt functions need is declared yet.
//
#if !defined( nAsyncClientNewsProcedures__tInitialize_h )
#define nAsyncClientNewsProcedures__tInitialize_h

#include "Switch/AsyncProcedure.h"

namespace nSwitch { class tUniqueName; }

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
	// HYPOTHESIS: slot 8, the name the callback at 0x005dcabe hands the notifier.
	virtual const nSwitch::tUniqueName& vfunction8();
};

// HYPOTHESIS: the object the slot 4 override calls 0x005dd5a9 on; not recovered.
class fn_005dd5a9_class
{
public:
	void fn_005dd5a9();
};

// Name from the exe's RTTI (.?AVtInitialize@nAsyncClientNewsProcedures@@).
namespace nAsyncClientNewsProcedures { class tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		tInitialize( fn_005dcb27_class* pMyRelay, fn_005dd5a9_class* param_2 );
		virtual ~tInitialize();
		virtual void vfunction5();

		// The callback the constructor registers.
		void fn_005dcabe( const nDataStore::tBuffer* pBuffer );
	protected:
		fn_005dcb27_class* fpMyRelay;
		fn_005dd5a9_class* field_48;
	};
}

#endif
