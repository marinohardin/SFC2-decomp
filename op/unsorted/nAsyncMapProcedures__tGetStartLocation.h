//	nAsyncMapProcedures__tGetStartLocation.h
//
//	nAsyncMapProcedures::tGetStartLocation, a procedure of the map server. Name from the exe's RTTI, vftable
//	0x007b3ed8. The constructor is 0x005ac897; scalar deleting destructor 0x005ac92b, destructor
//	0x005ac947.
//
#if !defined( nAsyncMapProcedures__tGetStartLocation_h )
#define nAsyncMapProcedures__tGetStartLocation_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncMapProcedures { class tGetStartLocation : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter type; the constructor only stores it.
		tGetStartLocation( void* relay );
		virtual ~tGetStartLocation();

	protected:
		// HYPOTHESIS: the relay the procedure belongs to (the constructor stores its argument).
		void* field_44;
	};
}

#endif
