//	nAsyncMapProcedures__tCorrectBaseAIBug.h
//
//	Name from the exe's RTTI (.?AVtCorrectBaseAIBug@nAsyncMapProcedures@@), whose base is
//	nSwitch::tAsyncProcedure. Vftable 0x007b3cf4; scalar deleting destructor 0x005aa6e6,
//	destructor 0x005aa702.
//
#if !defined( nAsyncMapProcedures__tCorrectBaseAIBug_h )
#define nAsyncMapProcedures__tCorrectBaseAIBug_h

#include "Switch/AsyncProcedure.h"

// Only the virtual destructor and one message handler are recovered.
namespace nAsyncMapProcedures { class tCorrectBaseAIBug : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tCorrectBaseAIBug();

		// HYPOTHESIS: a message handler of this class: it uses tAsyncProcedure's members, lies
		// beside this class's functions and logs "Fix BaseAIBug: ...".
		void fn_005aaca2( const nDataStore::tBuffer* buffer );
	};
}

#endif
