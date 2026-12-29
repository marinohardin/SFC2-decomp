//	fn_006e3ca0_pair.h: the entry of the timer table as 0x006e3ca0 builds it, shared by
//	fn_006E0000.cpp and fn_006E3000.cpp.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006e3ca0_pair_h
#define fn_006e3ca0_pair_h 1

#include "unsorted/fn_006e0520_owner.h"

// HYPOTHESIS: a counted fn_006e0520_owner and a value, built the way a pair is; the class is
// not known.
class fn_006e3ca0_pair
{
public:
	fn_006e3ca0_pair(const fn_006e0700_ref& first, const unsigned long& second);

	fn_006e0520_owner* m00;
	unsigned long m04;
};

#endif	// fn_006e3ca0_pair_h
