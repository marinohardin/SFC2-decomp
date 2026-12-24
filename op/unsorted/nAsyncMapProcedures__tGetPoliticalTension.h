//	nAsyncMapProcedures__tGetPoliticalTension.h
//
//	nAsyncMapProcedures::tGetPoliticalTension, a procedure of the map server. Name from the exe's RTTI, vftable
//	0x007b3e54. The constructor is 0x005ac284; scalar deleting destructor 0x005ac318, destructor
//	0x005ac334.
//
#if !defined( nAsyncMapProcedures__tGetPoliticalTension_h )
#define nAsyncMapProcedures__tGetPoliticalTension_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncMapProcedures { class tGetPoliticalTension : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter type; the constructor only stores it.
		tGetPoliticalTension( void* relay );
		virtual ~tGetPoliticalTension();

	protected:
		// HYPOTHESIS: the relay the procedure belongs to (the constructor stores its argument).
		void* field_44;
	};
}

#endif
