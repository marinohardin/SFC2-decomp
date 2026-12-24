//	nAsyncNotifyProcedures__tRegisterForNotify.h
//
#if !defined( nAsyncNotifyProcedures__tRegisterForNotify_h )
#define nAsyncNotifyProcedures__tRegisterForNotify_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tRegisterForNotify.h"

// Name from the exe's RTTI (.?AVtRegisterForNotify@nAsyncNotifyProcedures@@).
namespace nAsyncNotifyProcedures { class tRegisterForNotify : public nSwitch::tAsyncProcedure
	{
	public:
		// STARFLEETOP 0x005cb62e. HYPOTHESIS: the parameter type; the constructor only stores it.
		tRegisterForNotify( void* param_1 );
		virtual ~tRegisterForNotify();
		// HYPOTHESIS: the callback for message 2, which the constructor registers.
		void fn_005cb723( const nDataStore::tBuffer* buffer );
	protected:
		int32 field_44;
		// HYPOTHESIS: an address the reference count of which the destructor drops.
		tSmartPtr<tObject_005d3679> field_48;
		nStoredProcedureArguments::tRegisterForNotify field_4c;
	};
}

#endif
