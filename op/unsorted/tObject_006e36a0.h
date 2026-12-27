//	tObject_006e36a0.h: the timer table, shared by the 0x006e2000 and 0x006e3000 pages.
// Evidence:  calls (original name and file unknown)

#if !defined( tObject_006e36a0_h )
#define tObject_006e36a0_h

#include "unsorted/fn_0060ac82_tree.h"

// HYPOTHESIS: the timer table that tObject_006e3000 holds from +0x30; the
// second tree starts at +0x14 as its m44 does.
class tObject_006e36a0
{
public:
	fn_0060ac82_tree::iterator FUN_006e36a0(fn_0060ac82_tree::iterator param_1);
	fn_0060ac82_tree::iterator FUN_006e3790(fn_0060ac82_tree::iterator param_1, fn_0060ac82_tree::iterator param_2);

	fn_0060ac82_tree mTimers;
	fn_005d9441_tree m14;
};

#endif // tObject_006e36a0_h
