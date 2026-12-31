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

// FUNCTION: STARFLEETOP 0x006266f0
template<> inline std::vector<unsigned short>::iterator std::vector<unsigned short>::_Ucopy( const_iterator first, const_iterator last, iterator place )
{
	for ( ; first != last; ++place, ++first )
		allocator.construct( place, *first );
	return ( place );
}

namespace std
{
// FUNCTION: STARFLEETOP 0x00626720
template<> inline unsigned short *copy( const unsigned short *first, const unsigned short *last, unsigned short *place )
{
	for ( ; first != last; ++place, ++first )
		*place = *first;
	return ( place );
}

// FUNCTION: STARFLEETOP 0x00626750
template<> inline void _Construct( unsigned short *place, const unsigned short &value )
{
	new ( static_cast<void *>( place ) ) unsigned short( value );
}
}

// MATCH-ONLY: makes this unit emit the five instances above. Not a function of the original.
#pragma inline_depth( 0 )
class fn_emit_006266f0 : public std::vector<unsigned short>
{
public:
	void Emit( const unsigned short *first, const unsigned short *last, unsigned short *place )
	{
		_Ucopy( first, last, place );
		std::copy( first, last, place );
	}
};

void fn_emit_00626720( fn_emit_006266f0 *values, unsigned short *place )
{
	values->Emit( place, place, place );
}

void fn_emit_00626280( std::vector<unsigned short> *values, unsigned short *place, const unsigned short &value )
{
	values->capacity();
	values->size();
	std::_Construct( place, value );
}
#pragma inline_depth()
