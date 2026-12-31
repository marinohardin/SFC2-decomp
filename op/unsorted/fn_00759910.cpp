// Unit:      unsorted/fn_00759910.cpp
// Functions: 0x00759910 to 0x00759e60, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <vector>
#include "Tiger/tgfsys.h"

// FUNCTION: STARFLEETOP 0x00759910
template<> std::vector<tDir>::size_type std::vector<tDir>::size() const
{
	return _First == 0 ? 0 : _Last - _First;
}

// MATCH-ONLY: VC6 emits the specialization above only where it is called.
#pragma inline_depth( 0 )
unsigned int fn_emit_00759910( const std::vector<tDir>& dirs )
{
	return dirs.size();
}
#pragma inline_depth()
