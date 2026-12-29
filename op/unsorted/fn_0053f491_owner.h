//	fn_0053f491_owner.h: the vector-like class unsorted/fn_0053F000.cpp claims 0x0053f491 on,
//	shared with unsorted/tPreparedMissions.cpp, which calls it.

#if !defined( fn_0053f491_owner_h )
#define fn_0053f491_owner_h

#include "unsorted/fn_0053f491_elem.h"

// HYPOTHESIS: a vector-like class (first at 4, last at 8, end at 0xc) of the 0x74-byte
// elements of fn_0053f491_elem.h; this member destroys every element, frees the block and clears the three
// pointers, like a vector's tidy. The names are placeholders.
class fn_0053f491_owner
{
public:
	void fn_0053f491();

	long m_00;
	fn_0053f491_elem *m_04;
	fn_0053f491_elem *m_08;
	fn_0053f491_elem *m_0c;
};

#endif
