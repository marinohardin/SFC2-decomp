// Unit:      unsorted/fn_0074E000.cpp
// Functions: 0x0074e000 to 0x0074e4c4, 20 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <ios>
#include <fstream>

// HYPOTHESIS: the wide counterpart of 0x004043de. The final flag registers a standard stream.
// FUNCTION: STARFLEETOP 0x0074e3fa
template<> void std::basic_ios<unsigned short, std::char_traits<unsigned short> >::init(std::wstreambuf* buffer, bool standard)
{
	_Sb = buffer;
	_Tiestr = 0;
	_Fillch = std::_Widen(' ', (unsigned short*)0);
	_Init();
	if (!_Sb)
		setstate(badbit);
	if (standard)
		_Addstd();
}

// MATCH-ONLY: never called. Reach the protected init member at
// 0x0074e3fa without instantiating every member of basic_ios.
struct fn_0074e3fa_use : std::wios
{
	void apply(std::wstreambuf* buffer, bool standard);
};

void fn_0074e3fa_use::apply(std::wstreambuf* buffer, bool standard)
{
	init(buffer, standard);
}
