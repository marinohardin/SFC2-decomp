// Unit:      unsorted/fn_00626280.cpp
// Functions: 0x00626280 to 0x00626750, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#include <vector>

// The library's own bodies, written out so that the annotations have a definition to sit on.
// FUNCTION: STARFLEETOP 0x006264a0
template<> inline std::vector<unsigned short>::size_type std::vector<unsigned short>::capacity() const
{
	return ( _First == 0 ? 0 : _End - _First );
}

// FUNCTION: STARFLEETOP 0x006264c0
template<> inline std::vector<unsigned short>::size_type std::vector<unsigned short>::size() const
{
	return ( _First == 0 ? 0 : _Last - _First );
}

namespace std
{
// FUNCTION: STARFLEETOP 0x00626750
template<> inline void _Construct( unsigned short *place, const unsigned short &value )
{
	new ( static_cast<void *>( place ) ) unsigned short( value );
}
}

// MATCH-ONLY: makes this unit emit the three instances above. Not a function of the original.
#pragma inline_depth( 0 )
void fn_emit_00626280( std::vector<unsigned short> *values, unsigned short *place, const unsigned short &value )
{
	values->capacity();
	values->size();
	std::_Construct( place, value );
}
#pragma inline_depth()
