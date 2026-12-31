// Unit:      unsorted/fn_00627A80.cpp
// Functions: 0x00627a80 to 0x00627f00, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <memory>
#include "Tiger/tstring.h"

// HYPOTHESIS: the value node of a map keyed by tString with a four-byte mapped value, likely
// std::pair<const tString, int>. A stand-in class, as that pair's _Construct already names the copy
// at 0x0067c4d0.
struct fn_00627f00_value
{
	tString	first;
	int		second;
};

namespace std
{
// FUNCTION: STARFLEETOP 0x00627f00
template<> void _Construct( fn_00627f00_value* _P, const fn_00627f00_value& _V )
{
	new ( (void*)_P ) fn_00627f00_value( _V );
}
}
