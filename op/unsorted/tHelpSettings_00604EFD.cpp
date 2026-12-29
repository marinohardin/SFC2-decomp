// Unit:      unsorted/tHelpSettings_00604EFD.cpp
// Functions: 0x00604efd to 0x00604f1d, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "unsorted/tHelpSettings.h"

template<> std::vector< long >& std::vector< long >::operator=( const std::vector< long >& _X );

// MATCH-ONLY: the casts name the folded assignment by the element type it is claimed with.
// FUNCTION: STARFLEETOP 0x00604efd
void tHelpSettings::fn_00604efd( fn_005717f7_vector* topics )
{
	*(std::vector< long >*)topics = *(std::vector< long >*)&field_04;
}

// MATCH-ONLY: the casts name the folded assignment by the element type it is claimed with.
// FUNCTION: STARFLEETOP 0x00604f0d
void tHelpSettings::fn_00604f0d( fn_005717f7_vector* topics )
{
	*(std::vector< long >*)topics = *(std::vector< long >*)&field_14;
}

// MATCH-ONLY: the library's vector assignment for this element type, written out as the
// instance's explicit specialization so that it has source lines here, as in
// unsorted/fn_004CAB61.cpp.
// FUNCTION: STARFLEETOP 0x00604f1d
template<> inline
std::vector< long >& std::vector< long >::operator=( const std::vector< long >& _X )
{
	if( this == &_X )
		;
	else if( _X.size() <= size() )
	{
		iterator _S = std::copy( _X.begin(), _X.end(), _First );
		_Destroy( _S, _Last );
		_Last = _First + _X.size();
	}
	else if( _X.size() <= capacity() )
	{
		const_iterator _S = _X.begin() + size();
		std::copy( _X.begin(), _S, _First );
		_Ucopy( _S, _X.end(), _Last );
		_Last = _First + _X.size();
	}
	else
	{
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_First = allocator.allocate( _X.size(), (void*)0 );
		_Last = _Ucopy( _X.begin(), _X.end(), _First );
		_End = _Last;
	}
	return *this;
}

// MATCH-ONLY: never called; it makes the compiler emit the assignment above out of line.
void fn_00604f1d_use( std::vector< long >& a, const std::vector< long >& b )
{
	a = b;
}
