// Unit:      unsorted/fn_0050A000.cpp
// Functions: 0x0050a233 to 0x0050a25d, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0050a25d_objg00967c68
{
public:
	int fn_00509f99(int);
};

extern fn_0050a25d_objg00967c68 g_00967c68;

#include "unsorted/fn_0050a25d.h"

// FUNCTION: STARFLEETOP 0x0050a25d
void fn_0050a25d( int *view )
{
	g_00967c68.fn_00509f99((int)view);
}
