//	nAsyncMapProcedures__tCreateBaseAIs.h
//
//	Name from the exe's RTTI (.?AVtCreateBaseAIs@nAsyncMapProcedures@@), whose base is
//	nSwitch::tAsyncProcedure. Vftable 0x007b3d20; scalar deleting destructor 0x005aaf64,
//	destructor 0x005aaf80.
//
#if !defined( nAsyncMapProcedures__tCreateBaseAIs_h )
#define nAsyncMapProcedures__tCreateBaseAIs_h

#include "Switch/AsyncProcedure.h"

// HYPOTHESIS: the two 16-byte members are STL vectors of elements not yet recovered; only
// their destructors are known (0x005aae14 and 0x005521be).
struct fn_005aae14_vector
{
	~fn_005aae14_vector();
	int8u field_00[0x10];
};

struct fn_005521be_vector
{
	~fn_005521be_vector();
	int8u field_00[0x10];
};

namespace nAsyncMapProcedures { class tCreateBaseAIs : public nSwitch::tAsyncProcedure
{
public:
	// HYPOTHESIS: the argument is the relay's field at +0xd4 (unsorted/fn_005C1000.cpp).
	tCreateBaseAIs( void* arg );
	virtual ~tCreateBaseAIs();
protected:
	// HYPOTHESIS: not recovered.
	int8u field_44[0x4];
	fn_005aae14_vector field_48;
	fn_005521be_vector field_58;
}; }

// 0x68: the relay allocates 0x68 bytes for it (unsorted/fn_005C1000.cpp).
typedef char nAsyncMapProcedures_tCreateBaseAIs_size_is_0x68[ sizeof( nAsyncMapProcedures::tCreateBaseAIs ) == 0x68 ? 1 : -1 ];

#endif
