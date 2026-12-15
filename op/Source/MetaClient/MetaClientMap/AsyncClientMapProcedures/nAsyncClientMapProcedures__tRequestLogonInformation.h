//	nAsyncClientMapProcedures__tRequestLogonInformation.h
//
//	Name from the exe's RTTI (.?AVtRequestLogonInformation@nAsyncClientMapProcedures@@), whose
//	base is nSwitch::tAsyncProcedure. Vftable 0x007b4f2c; scalar deleting destructor
//	0x005e0faa, destructor 0x005e0fc6.
//
#if !defined( nAsyncClientMapProcedures__tRequestLogonInformation_h )
#define nAsyncClientMapProcedures__tRequestLogonInformation_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncClientMapProcedures { class tRequestLogonInformation : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tRequestLogonInformation();

		// HYPOTHESIS: the procedure's start, slot 5 as in the map initialize procedure.
		virtual void vfunction5();
	};
}

// HYPOTHESIS: the size; no member of the procedure's own is recovered.
typedef char nAsyncClientMapProcedures_tRequestLogonInformation_size_is_0x44[ sizeof( nAsyncClientMapProcedures::tRequestLogonInformation ) == 0x44 ? 1 : -1 ];

#endif
