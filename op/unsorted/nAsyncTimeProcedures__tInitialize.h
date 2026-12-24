//	nAsyncTimeProcedures__tInitialize.h
//
#if !defined( nAsyncTimeProcedures__tInitialize_h )
#define nAsyncTimeProcedures__tInitialize_h

#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtInitialize@nAsyncTimeProcedures@@).
namespace nAsyncTimeProcedures { class tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tInitialize();
		// The parameter name is from the validate( relay ) text; its type is not known.
		tInitialize( void* relay );
		// HYPOTHESIS: the callbacks for the two messages the constructor registers, 0 and 1.
		void fn_005c5a63( const nDataStore::tBuffer* buffer );
		void fn_005c5aec( const nDataStore::tBuffer* buffer );
	protected:
		int32 field_44;
		tSmartPtr<tObject_005d3679> field_48;
	};
}

#endif
