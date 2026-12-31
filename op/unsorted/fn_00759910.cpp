// Unit:      unsorted/fn_00759910.cpp
// Functions: 0x00759910 to 0x00759e60, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <vector>
#include "Tiger/tgfsys.h"

// FUNCTION: STARFLEETOP 0x00759910
template<> std::vector<tDir>::size_type std::vector<tDir>::size() const
{
	return _First == 0 ? 0 : _Last - _First;
}

// MATCH-ONLY: VC6 emits the specialization above only where it is called.
#pragma inline_depth( 0 )
unsigned int fn_emit_00759910( const std::vector<tDir>& dirs )
{
	return dirs.size();
}
#pragma inline_depth()

namespace std { template<> inline void _Construct( tDir* _P, const tDir& _V ); }

// MATCH-ONLY: the original calls its own copy of _Construct (0x00759e20) in the two loops below.
#pragma inline_depth( 0 )

// FUNCTION: STARFLEETOP 0x00759ac0
template<> std::vector<tDir>::iterator std::vector<tDir>::_Ucopy( const_iterator first, const_iterator last, iterator out )
{
	for ( ; first != last; ++out, ++first )
		std::_Construct( out, *first );
	return out;
}

// FUNCTION: STARFLEETOP 0x00759d90
template<> void std::vector<tDir>::_Ufill( iterator out, size_type count, const tDir& value )
{
	for ( ; 0 < count; --count, ++out )
		std::_Construct( out, value );
}

#pragma inline_depth()

// MATCH-ONLY: VC6 emits the two specializations above only where they are called.
struct fn_emit_00759ac0 : std::vector<tDir>
{
	void emit( const tDir* first, const tDir* last, tDir* out );
};

#pragma inline_depth( 0 )
void fn_emit_00759ac0::emit( const tDir* first, const tDir* last, tDir* out )
{
	_Ucopy( first, last, out );
	_Ufill( out, 1, *first );
}
#pragma inline_depth()

namespace std
{

// FUNCTION: STARFLEETOP 0x00759dc0
template<> void fill( tDir* first, tDir* last, const tDir& value )
{
	for ( ; first != last; ++first )
		*first = value;
}

// FUNCTION: STARFLEETOP 0x00759df0
template<> tDir* copy_backward( tDir* first, tDir* last, tDir* out )
{
	while ( first != last )
		*--out = *--last;
	return out;
}

}

// The library's _Construct for a tDir. MATCH-ONLY: written as a specialization.
// FUNCTION: STARFLEETOP 0x00759e20
template<> inline void std::_Construct( tDir* _P, const tDir& _V )
{
	new( _P ) tDir( _V );
}
