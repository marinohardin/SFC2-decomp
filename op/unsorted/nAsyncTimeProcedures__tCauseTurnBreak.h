//	nAsyncTimeProcedures__tCauseTurnBreak.h
//
//	Name from the exe's RTTI (.?AVtCauseTurnBreak@nAsyncTimeProcedures@@), vftable 0x007b42e0.
//	The constructor is 0x005c57e1; scalar deleting destructor 0x005c5849, destructor 0x005c5865.
//
#if !defined( nAsyncTimeProcedures__tCauseTurnBreak_h )
#define nAsyncTimeProcedures__tCauseTurnBreak_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncTimeProcedures { class tCauseTurnBreak : public nSwitch::tAsyncProcedure
	{
	public:
		tCauseTurnBreak( void* relay );
		virtual ~tCauseTurnBreak();
		// HYPOTHESIS: the callback for the message the constructor registers, 4.
		void fn_005c5870( const nDataStore::tBuffer* buffer );

	private:
		// HYPOTHESIS: the relay that starts the procedure; its type is not recovered.
		void* field_44;
	};
}

#endif
