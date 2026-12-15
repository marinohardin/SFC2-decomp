//	nAsyncMapProcedures__tCreateBaseAIs.h
//
//	Name from the exe's RTTI (.?AVtCreateBaseAIs@nAsyncMapProcedures@@), whose base is
//	nSwitch::tAsyncProcedure. Vftable 0x007b3d20; scalar deleting destructor 0x005aaf64,
//	destructor 0x005aaf80.
//
#if !defined( nAsyncMapProcedures__tCreateBaseAIs_h )
#define nAsyncMapProcedures__tCreateBaseAIs_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncMapProcedures { class tCreateBaseAIs : public nSwitch::tAsyncProcedure
{
public:
	// HYPOTHESIS: the argument is the relay's field at +0xd4 (unsorted/fn_005C1000.cpp).
	tCreateBaseAIs( void* arg );
	virtual ~tCreateBaseAIs();
protected:
	// HYPOTHESIS: members not recovered.
	int8u field_44[0x24];
}; }

// 0x68: the relay allocates 0x68 bytes for it (unsorted/fn_005C1000.cpp).
typedef char nAsyncMapProcedures_tCreateBaseAIs_size_is_0x68[ sizeof( nAsyncMapProcedures::tCreateBaseAIs ) == 0x68 ? 1 : -1 ];

#endif
