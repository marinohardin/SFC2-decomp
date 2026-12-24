//	nAsyncMapProcedures__tBaseTransitionVictoryPointAdjustment.h
//
//	Name from the exe's RTTI, vftable 0x007b3c70. The constructor is 0x005a94bd; scalar deleting
//	destructor 0x005a951d, destructor 0x005a9539.
//
#if !defined( nAsyncMapProcedures__tBaseTransitionVictoryPointAdjustment_h )
#define nAsyncMapProcedures__tBaseTransitionVictoryPointAdjustment_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncMapProcedures { class tBaseTransitionVictoryPointAdjustment : public nSwitch::tAsyncProcedure
	{
	public:
		tBaseTransitionVictoryPointAdjustment();
		virtual ~tBaseTransitionVictoryPointAdjustment();
		// HYPOTHESIS: the callback for the message the constructor registers, 14.
		void fn_005a9544( const nDataStore::tBuffer* buffer );
	};
}

#endif
