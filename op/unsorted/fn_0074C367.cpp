// Unit:      unsorted/fn_0074C367.cpp
// Functions: 0x0074c367 to 0x0074c5d3, 11 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <locale>

// FUNCTION: STARFLEETOP 0x0074c3f6
bool std::locale::_Iscloc() const
{
	std::_Lockit lock;
	return _Ptr == _Locimp::_Clocptr ||
		( _Ptr->_Xpar && _Locimp::_Global == _Locimp::_Clocptr );
}
