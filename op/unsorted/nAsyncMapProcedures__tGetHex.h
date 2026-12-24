//	nAsyncMapProcedures__tGetHex.h
//
//	Name from the exe's RTTI, vftable 0x007b3dd0. The constructor is 0x005abbd9; scalar deleting
//	destructor 0x005abc41, destructor 0x005abc5d.
//
#if !defined( nAsyncMapProcedures__tGetHex_h )
#define nAsyncMapProcedures__tGetHex_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncMapProcedures { class tGetHex : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter follows the sibling procedures of this namespace.
		tGetHex( void* relay );
		virtual ~tGetHex();
		// HYPOTHESIS: the callback for the message the constructor registers, 10.
		void fn_005abc68( const nDataStore::tBuffer* buffer );

	protected:
		// HYPOTHESIS: the relay the procedure belongs to (the constructor stores its argument).
		void* field_44;
	};
}

#endif
