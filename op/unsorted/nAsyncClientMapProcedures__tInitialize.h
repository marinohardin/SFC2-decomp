//	nAsyncClientMapProcedures__tInitialize.h
//
//	nAsyncClientMapProcedures::tInitialize, a procedure of the client map.
//
#if !defined( nAsyncClientMapProcedures__tInitialize_h )
#define nAsyncClientMapProcedures__tInitialize_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/tAddressMgr.h"

class fn_005e5bd7_class;

namespace nAsyncClientMapProcedures
{

	// Name from the exe's RTTI (.?AVtInitialize@nAsyncClientMapProcedures@@).
	class tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		// The parameter's member name is from the validate( fpMyRelay ) text.
		tInitialize( fn_005e5bd7_class* pMyRelay );
		virtual ~tInitialize();
		// HYPOTHESIS: the callback for message 0 is 0x005dfb86 (its address sits in this unit
		// before the other two; the instruction holding it could not be read).
		void fn_005dfb86( const nDataStore::tBuffer* buffer );
		void fn_005dfc37( const nDataStore::tBuffer* buffer );
		void fn_005dfdab( const nDataStore::tBuffer* buffer );
		virtual void vfunction5();
	protected:
		// Name from the original's validate text.
		tSmartPtr<tObject_005d3679> fpMapRelayAddress;
		fn_005e5bd7_class* fpMyRelay;
	};
}

#endif
