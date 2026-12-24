//	nAsyncMapProcedures__tProcessMap.h
//
//	Name from the exe's RTTI, vftable 0x007b3ff0. The constructor is 0x005b26e4; scalar deleting
//	destructor 0x005b274c, destructor 0x005b2768.
//
#if !defined( nAsyncMapProcedures__tProcessMap_h )
#define nAsyncMapProcedures__tProcessMap_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncMapProcedures { class tProcessMap : public nSwitch::tAsyncProcedure
	{
	public:
		tProcessMap( void* relay );
		virtual ~tProcessMap();
		// HYPOTHESIS: the callback for the message the constructor registers, 4.
		void fn_005b2773( const nDataStore::tBuffer* buffer );

	private:
		// HYPOTHESIS: the relay that starts the procedure; its type is not recovered.
		void* field_44;
	};
}

#endif
