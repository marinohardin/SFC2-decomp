// Unit:      unsorted/fn_0056B000.cpp
// Functions: 0x0056b097 to 0x0056bda8, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0056babd_owner
{
public:
	int fn_0056babd(int a1);
	int fn_0056bb31(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x0056babd
int fn_0056babd_owner::fn_0056babd(int a1)
{
	return fn_0056bb31(m_8, 1, a1);
}

#include <new>

#include "unsorted/tAuctionItem.h"

// HYPOTHESIS: the library allocator's construct() instantiation for tAuctionItem.
// FUNCTION: STARFLEETOP 0x0056bda8
void fn_0056bda8(tAuctionItem* _P, const tAuctionItem& _V)
{
	new ((void*)_P) tAuctionItem(_V);
}
