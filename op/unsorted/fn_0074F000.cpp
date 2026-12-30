// Unit:      unsorted/fn_0074F000.cpp
// Functions: 0x0074f19a to 0x0074ff99, 25 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <locale>

// FUNCTION: STARFLEETOP 0x0074fd64
template<> int std::messages<unsigned short>::do_open(const std::string&, const std::locale&) const
{
	return 0;
}

// MATCH-ONLY: the table of virtual members emits the specialization above.
template class std::messages<unsigned short>;
