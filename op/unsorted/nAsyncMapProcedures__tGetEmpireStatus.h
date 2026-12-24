//	nAsyncMapProcedures__tGetEmpireStatus.h
//
//	nAsyncMapProcedures::tGetEmpireStatus, a procedure of the map server. Name from the exe's RTTI, vftable
//	0x007b3da4. The constructor is 0x005aba18; scalar deleting destructor 0x005abaac, destructor
//	0x005abac8.
//
#if !defined( nAsyncMapProcedures__tGetEmpireStatus_h )
#define nAsyncMapProcedures__tGetEmpireStatus_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncMapProcedures { class tGetEmpireStatus : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter type; the constructor only stores it.
		tGetEmpireStatus( void* relay );
		virtual ~tGetEmpireStatus();

	protected:
		// HYPOTHESIS: the relay the procedure belongs to (the constructor stores its argument).
		void* field_44;
	};
}

#endif
