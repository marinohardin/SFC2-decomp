// Unit:      unsorted/fn_0042D000.cpp
// Functions: 0x0042d079 to 0x0042d347, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <sstream>
#include <string>

// The library's stringstream::str().
// MATCH-ONLY: written as a specialization so its body sits in this unit.
// FUNCTION: STARFLEETOP 0x0042d292
template<> std::basic_string<char, std::char_traits<char>, std::allocator<char> > std::basic_stringstream<char, std::char_traits<char>, std::allocator<char> >::str() const
{
	return _Sb.str();
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
std::string fn_0042d292_use( const std::stringstream& stream )
{
	return stream.str();
}
