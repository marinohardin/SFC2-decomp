//	nAsyncMapProcedures__tTakeCensus.h
//
//	Name from the exe's RTTI (.?AVtTakeCensus@nAsyncMapProcedures@@), whose base is
//	nSwitch::tAsyncProcedure. Vftable 0x007b4100: the scalar deleting destructor 0x005b3825 in
//	slot 0 and 0x005b40e8 in slot 4 (vfunction5, the procedure's start); the other slots are
//	tAsyncProcedure's. Destructor 0x005b3841.
//
#if !defined( nAsyncMapProcedures__tTakeCensus_h )
#define nAsyncMapProcedures__tTakeCensus_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncMapProcedures { class tTakeCensus : public nSwitch::tAsyncProcedure
{
public:
	virtual ~tTakeCensus();
	virtual void vfunction5();
}; }

// HYPOTHESIS: the size; no member of the procedure's own is recovered.
typedef char nAsyncMapProcedures_tTakeCensus_size_is_0x44[ sizeof( nAsyncMapProcedures::tTakeCensus ) == 0x44 ? 1 : -1 ];

#endif
