//	tSFCCallback.h
//
//	The callback of the network layer, one global object at 0x008f5ac0. Name from the exe's RTTI
//	(base tNetCallback), vftable 0x00798634.
//
#if !defined( tSFCCallback_h )
#define tSFCCallback_h

#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/tNetCallback.h"

// Layout from the destructor 0x00430bea, which destroys three vectors; the next global,
// 0x008f5af8, leaves the class at most 0x38 bytes. HYPOTHESIS: the names and argument types of
// the virtuals (they pop 8, 16 and 4 bytes) and the elements of the vectors.
class tSFCCallback : public tNetCallback
{
public:
	tSFCCallback();
	virtual ~tSFCCallback();
	virtual void vfunction2( int param_1, int param_2 );	// 0x00430d65
	virtual void vfunction3( int param_1, int param_2, int param_3, int param_4 );	// 0x00430e6b
	virtual int vfunction4( int param_1 );	// 0x00430f2b
	// The destructor calls these three in this order.
	void fn_00430c76();
	void fn_00430ccb();
	void fn_00430d0d();
	// HYPOTHESIS: a member of this class: it takes the first of the records vfunction2 queues in
	// field_04, returns its number and stores its other dword; 0 and 0 when there is none.
	int fn_00430dea( int* param_1 );
	// HYPOTHESIS: members of this class: each takes the first number queued in field_14 or
	// field_24 and returns it, 0 when there is none.
	int fn_00430ec8();
	int fn_00430fe1();

	fn_005717f7_vector field_04;
	fn_005717f7_vector field_14;
	fn_005717f7_vector field_24;
};

typedef char tSFCCallback_size_is_0x34[ sizeof( tSFCCallback ) == 0x34 ? 1 : -1 ];

#endif
