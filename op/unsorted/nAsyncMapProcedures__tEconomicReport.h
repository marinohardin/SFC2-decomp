//	nAsyncMapProcedures__tEconomicReport.h
//
//	nAsyncMapProcedures::tEconomicReport, a procedure of the map server.
//
#if !defined( nAsyncMapProcedures__tEconomicReport_h )
#define nAsyncMapProcedures__tEconomicReport_h

#include "Switch/AsyncProcedure.h"

class tMapRelayS;

// Name from the exe's RTTI; the constructor and the virtual destructor are recovered.
namespace nAsyncMapProcedures { class tEconomicReport : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter types; the map relay's factory (unsorted/tMapRelayS_005C11CB.cpp)
		// passes itself and its +0xd4.
		tEconomicReport( tMapRelayS* param_1, void* param_2 );
		virtual ~tEconomicReport();

	protected:
		tMapRelayS* field_44;
		void* field_48;
	};
}

#endif
