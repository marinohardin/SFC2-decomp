// Unit:      unsorted/fn_00524136.cpp
// Functions: 0x00524136 to 0x00524136, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <locale>

// MATCH-ONLY: a use of the facet id, so that the unit instantiates the static data member whose
// initializer the original has here; its guard byte, 0x00c8193c, is the one of that member.
// FUNCTION: STARFLEETOP 0x00524136 _$E21
size_t fn_emit_00524136()
{
	return std::ctype<unsigned short>::id;
}
