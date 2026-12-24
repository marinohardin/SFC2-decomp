//	fn_00521e11_owner.h: the owner of 0x00521e11.
// Evidence:  accesses (original name and file unknown)

#ifndef fn_00521e11_owner_h
#define fn_00521e11_owner_h 1

#include <vector>
#include "unsorted/fn_0051cb7d_element.h"

struct fn_00521e11_owner {
	void fn_00521e11(int param_1);
	// HYPOTHESIS: the owner is the vector itself; this forwards to the library's insert (0x0052210d,
	// claimed in unsorted/fn_00522000.cpp).
	void fn_0052210d(int a, int b, int c)
	{
		((std::vector< fn_0051cb7d_element > *)this)->insert((fn_0051cb7d_element *)a, b, *(const fn_0051cb7d_element *)c);
	}
	int field_0;
	int field_4;
	int field_8;
};

#endif // fn_00521e11_owner_h
