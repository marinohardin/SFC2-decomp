// Unit:      unsorted/fn_0041A000.cpp
// Functions: 0x0041a061 to 0x0041af9d, 32 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_00404230_open.h"

// FUNCTION: STARFLEETOP 0x0041a581
std::ofstream::~ofstream()
{
}

// HYPOTHESIS: a caller in the original constructs a std::ofstream and so uses this instantiation.
template class std::basic_ofstream<char, std::char_traits<char> >;
