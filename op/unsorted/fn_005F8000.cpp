// Unit:      unsorted/fn_005F8000.cpp
// Functions: 0x005f802e to 0x005f802e, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <xlocale>

// FUNCTION: STARFLEETOP 0x005f802e _$E13

// MATCH-ONLY: the use makes the unit emit the initializer of std::ctype<unsigned short>::id.
std::locale::id* fn_emit_005f802e()
{
	return &std::ctype<unsigned short>::id;
}
