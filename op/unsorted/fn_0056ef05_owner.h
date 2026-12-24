//	fn_0056ef05_owner.h: the stand-in for nDatabase::tDatabase that 0x0056ef05 is claimed on.
// Evidence:  the claim in unsorted/fn_0056E000.cpp and its caller 0x0056c414

#ifndef fn_0056ef05_owner_h
#define fn_0056ef05_owner_h 1

#include "Common/Thread/Optex.h"
#include "unsorted/fn_00571a58_owner.h"
#include "unsorted/fn_00571a7a_vector.h"

class tTurn;
namespace nDatabase { template <class T> class tQuery; }

// HYPOTHESIS: the LockingQueryDB member template of 0x0056f05f, instantiated for tTurn; this
// stand-in for tDatabase mirrors that unit's. The result's push_back is 0x00571a58.
class fn_0056ef05_owner {
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual void MultiLock(fn_00571a7a_vector *objects, bool mustLockAll);
	void fn_0056ef05(const nDatabase::tQuery<tTurn> &query, fn_00571a58_owner *result, bool mustLockAll);
	tOptex fAccess;
	fn_005719df_map fTypeIndex;
};

#endif // fn_0056ef05_owner_h
