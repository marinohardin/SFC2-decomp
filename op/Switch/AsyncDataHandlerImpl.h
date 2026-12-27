#ifndef AsyncDataHandlerImpl_h
#define AsyncDataHandlerImpl_h 1

#include <vector>

#include "Common/SmartPtr.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "Switch/AsyncDataHandler.h"

namespace nSwitch { class tObject_007197c0;

	// The object tAsyncDataHandler holds at +0xb4: RTTI names the class, whose vftable is
	// 0x007bb75c; its destructor is 0x0071a5f0.
	// The calls at 0x0071adab and 0x0071adb6 use the same tImpl receiver.
	// HYPOTHESIS: +0x20 guards the current procedures (the assertion at
	// 0x0071b36c names pCurProcedures), +0x38 the IDs available for reuse.
	// HYPOTHESIS: the results of slots 1 and 2
	// (0x0071a8c0, 0x0071aaa0) are not known to be void.
	class tAsyncDataHandler::tImpl
	{
	public:
		// Name from RTTI, spelled as there; declared here so that its own header can define it.
		class tAsyncDataHandlerExcpetion;

		tImpl( tAsyncDataHandler* handler );	// 0x0071a490
		virtual ~tImpl();	// slot 0
		virtual void fn_slot1( int32u arg, tCallback<tAsyncProcedure**>* callback );
		virtual void fn_slot2( int32u arg1, int32u arg2 );
		// 0x0071b4b0 (ret 4): sign-extends the word it is given. HYPOTHESIS: the result.
		virtual void fn_slot3( int16 id );

		typedef tSingleAccessWrapper< std::vector<tObject_007197c0*> > tProcedures;
		void fn_0071afa0( nSwitch::tObject_007197c0* procedure );
		int16 fn_0071b150( int32u arg, tConstSmartPtr<tRefCount> object );
		tObject_007197c0* fn_0071b2e0( int16 id );
		// HYPOTHESIS: 0x0071b4d0, the work item's function; the constructor hands it to field_50.
		void fn_0071b4d0( int32 id );

		tAsyncDataHandler* field_04;
		// HYPOTHESIS: the element type. The destructor deletes the elements through 0x007186e0; the
		// member's own destructor (0x0071bba0) is claimed with this type.
		tSingleAccessWrapper< std::vector<int16> > field_08;
		tProcedures field_20;
#if defined( ASYNC_DATA_HANDLER_IMPL_FOLDED )
		// MATCH-ONLY: the member's destructor (0x0071c040) is claimed with this element type.
		tSingleAccessWrapper< std::vector< tCallback<unsigned long>* > > field_38;
#else
		tSingleAccessWrapper< std::vector<int16> > field_38;
#endif
		// HYPOTHESIS: the work item slot 3 queues on the thread pool.
		tCallback<int32>* field_50;
	};

	typedef char tImpl_size_is_0x54[ sizeof( tAsyncDataHandler::tImpl ) == 0x54 ? 1 : -1 ];
}

#endif	// AsyncDataHandlerImpl_h
