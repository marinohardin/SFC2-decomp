// Unit:      unsorted/fn_00610000.cpp
// Functions: 0x00610000 to 0x00610f50, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_00619af0_owner.h"

// HYPOTHESIS: the error class with vtable 0x007b65f0, which has no name in the exe. It is the class
// unsorted/fn_00616000_Error.h declares without its base, so the two are to be merged.
class fn_006107f0_owner : public fn_00619af0_owner
{
public:
	fn_006107f0_owner( const fn_006107f0_owner& other );
};

// HYPOTHESIS: the compiler's implicit copy constructor, written out.
// FUNCTION: STARFLEETOP 0x006107f0
fn_006107f0_owner::fn_006107f0_owner( const fn_006107f0_owner& other )
	: fn_00619af0_owner( other )
{
}
