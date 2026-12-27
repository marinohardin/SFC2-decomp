//	fn_006e7f40_ref.h: a smart pointer, shared by fn_006E7000.cpp and fn_006E7E90.cpp.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006e7f40_ref_h
#define fn_006e7f40_ref_h 1

#include "unsorted/fn_006e0520_owner.h"

// HYPOTHESIS: a smart pointer's assignment from a plain pointer; the pointee is counted at +4 as
// fn_006e0520_owner is, and may be another class.
class fn_006e7f40_ref
{
public:
	fn_006e0520_owner* fn_006e7f40( fn_006e0520_owner* object );

	fn_006e0520_owner* mPtr;
};

#endif
