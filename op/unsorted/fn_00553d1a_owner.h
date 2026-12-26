//	fn_00553d1a_owner.h: the owner of 0x00553d1a (unsorted/fn_00553D1A.cpp).
// Evidence:  calls (original name and file unknown)

#if !defined( fn_00553d1a_owner_h )
#define fn_00553d1a_owner_h

#include <vector>

// HYPOTHESIS: neither the owner nor the element is known; the bytes give a vector at 0x10 whose
// elements are 0xf8 bytes.
struct fn_00553d1a_elem
{
	char pad00[0xf8];
};

class fn_00553d1a_owner
{
public:
	fn_00553d1a_elem* fn_00553d1a();

	char pad00[0x10];
	std::vector< fn_00553d1a_elem > m_10;
};

#endif
