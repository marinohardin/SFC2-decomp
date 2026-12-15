//	nAsyncMapProcedures__tMoveAIs.h
//
//	Name from the exe's RTTI (.?AVtMoveAIs@nAsyncMapProcedures@@), whose base is
//	nSwitch::tAsyncProcedure. Vftable 0x007b3f5c: the scalar deleting destructor 0x005ae56b in
//	slot 0 and 0x005af179 in slot 4 (vfunction5, the procedure's start); the other slots are
//	tAsyncProcedure's. Destructor 0x005ae587.
//
#if !defined( nAsyncMapProcedures__tMoveAIs_h )
#define nAsyncMapProcedures__tMoveAIs_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncMapProcedures { class tMoveAIs : public nSwitch::tAsyncProcedure
{
public:
	virtual ~tMoveAIs();
	virtual void vfunction5();
}; }

// HYPOTHESIS: the size; no member of the procedure's own is recovered (the turn break
// procedure sends tMoveAIRequest, which may be built here).
typedef char nAsyncMapProcedures_tMoveAIs_size_is_0x44[ sizeof( nAsyncMapProcedures::tMoveAIs ) == 0x44 ? 1 : -1 ];

#endif
