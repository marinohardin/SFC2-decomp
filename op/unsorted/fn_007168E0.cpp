// Unit:      unsorted/fn_007168E0.cpp
// Functions: 0x007168e0 to 0x007168e0, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <locale>

// HYPOTHESIS: the getter is folded with the library's numpunct<char>::do_decimal_point, the name
// the symbol table has: the byte at +0x0c.
// FUNCTION: STARFLEETOP 0x007168e0
template<> char std::numpunct<char>::do_decimal_point() const
{
	return _Dp;
}

// MATCH-ONLY: never called; makes VC6 emit 0x007168e0, an inline member, in this unit.
class fn_emit_007168e0 : public std::numpunct<char>
{
public:
	typedef std::numpunct<char> Facet;
	char emit() const;
};

#pragma inline_depth(0)
char fn_emit_007168e0::emit() const
{
	return this->Facet::do_decimal_point();
}
#pragma inline_depth()
