//	nAsyncClientMapProcedures__tMoveResponse.h
//
//	Name from the exe's RTTI (.?AVtMoveResponse@nAsyncClientMapProcedures@@), whose base is
//	nSwitch::tAsyncProcedure. Vftable 0x007b4e40; scalar deleting destructor 0x005e0322,
//	destructor 0x005e033e.
//
#if !defined( nAsyncClientMapProcedures__tMoveResponse_h )
#define nAsyncClientMapProcedures__tMoveResponse_h

#include "Switch/AsyncProcedure.h"

class fn_005e5bd7_class;

namespace nAsyncClientMapProcedures { class tMoveResponse : public nSwitch::tAsyncProcedure
	{
	public:
		// Parameter name from the validate text. HYPOTHESIS: the relay tInitialize takes.
		tMoveResponse( fn_005e5bd7_class* relay );
		virtual ~tMoveResponse();
		// HYPOTHESIS: the callback registered for message 4 (the RTTI names a
		// tMemberCallback<tMoveResponse,const nDataStore::tBuffer*>).
		void fn_005e0349( const nDataStore::tBuffer* buffer );
	protected:
		fn_005e5bd7_class* field_44;
	};
}

// HYPOTHESIS: the size; no member is recovered after the relay.
typedef char nAsyncClientMapProcedures_tMoveResponse_size_is_0x48[ sizeof( nAsyncClientMapProcedures::tMoveResponse ) == 0x48 ? 1 : -1 ];

#endif
