// Unit:      unsorted/fn_00754000.cpp
// Functions: 0x00754045 to 0x00754f9a, 37 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <locale>
#include "unsorted/fn_00405f77_assign.h"
#include "unsorted/fn_00406540_Iter.h"
#include "unsorted/tFx_Base.h"
#include "unsorted/tEntityShip.h"

// FUNCTION: STARFLEETOP 0x007549f5
bool tFx_Base::vfunction6()
{
	// MATCH-ONLY: the byte is returned as it is; a char converted to bool is compared with 0.
	return *(bool*)&field_0d;
}

// FUNCTION: STARFLEETOP 0x00754a9b
tID tEntityShip::fn_00754a9b()
{
	return fID;
}

// HYPOTHESIS: 0x00754100 installs the messages<char> table at 0x007bd930.
// FUNCTION: STARFLEETOP 0x00754e43
template<> inline std::messages<char>::~messages()
{
	delete[] _No;
	delete[] _Yes;
}

// MATCH-ONLY: emit the ordinary messages destructor at 0x00754e43 in this unit.
template class std::messages<char>;

// HYPOTHESIS: the table at 0x007bd898 identifies the narrow time_get facet.
// FUNCTION: STARFLEETOP 0x00754e9e
template<> inline std::time_get<char, std::istreambuf_iterator<char, std::char_traits<char> > >::~time_get()
{
	delete[] _Days;
	delete[] _Months;
}

// MATCH-ONLY: emit the ordinary time_get destructor at 0x00754e9e in this unit.
template class std::time_get<char, std::istreambuf_iterator<char, std::char_traits<char> > >;

// HYPOTHESIS: both moneypunct variants share the base table at 0x007bd958.
// FUNCTION: STARFLEETOP 0x00754efc
template<> inline std::_Mpunct<char>::~_Mpunct()
{
	delete[] _Mgr;
	delete[] _Mcs;
	delete[] _Mps;
	delete[] _Mns;
}

// MATCH-ONLY: emit only the destructor. fn_00756000.cpp owns _Makpat.
void fn_emit_00754efc(std::_Mpunct<char>* facet)
{
	typedef std::_Mpunct<char> tFacet;
	facet->tFacet::~tFacet();
}

#include <string>

// FUNCTION: STARFLEETOP 0x00754f4c
template<> inline void std::string::resize(size_type count)
{
	if (count <= _Len)
		erase(count);
	else
		append(count - _Len, '\0');
}

// MATCH-ONLY: taking the address emits the one-argument resize at 0x00754f4c.
void (std::string::*g_fn_00754f4c)(std::string::size_type) = &std::string::resize;
