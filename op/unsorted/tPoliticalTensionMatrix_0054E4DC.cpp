// Unit:      unsorted/tPoliticalTensionMatrix_0054E4DC.cpp
// Functions: 0x0054e4dc to 0x0054e509, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

// HYPOTHESIS: the out-of-line element copy construction 0x0053c357 (the library's _Construct); the
// element type its other caller uses is declared in unsorted/fn_00572000.cpp.
struct fn_00572ac3_elem;
void fn_0053c357( fn_00572ac3_elem* dst, const fn_00572ac3_elem& src );

#include "unsorted/fn_0045beac_object.h"
#include "unsorted/tPoliticalTensionMatrix.h"

// HYPOTHESIS: the element of the vector assigned below: 0x20 bytes with a virtual destructor first
// in its vtable, as the assignment strides and destroys; its real type is not known. It is likely
// fn_00572ac3_elem, whose copy construction it shares.
struct fn_0054e509_elem
{
	virtual ~fn_0054e509_elem();
	// MATCH-ONLY: the original assigns the element through 0x0045beac, which the casts name.
	fn_0054e509_elem& operator=( const fn_0054e509_elem& other )
	{
		*(fn_0045beac_object*)this = *(const fn_0045beac_object*)&other;
		return *this;
	}

	char	pad04[0x1c];
};

namespace std
{
// MATCH-ONLY: names the out-of-line copy 0x0053c357 as this element's _Construct.
template<> inline void _Construct( fn_0054e509_elem* _P, const fn_0054e509_elem& _V )
{
	fn_0053c357( (fn_00572ac3_elem*)_P, *(const fn_00572ac3_elem*)&_V );
}
};

// MATCH-ONLY: the assignment below is specialized before its first use.
template<>
std::vector< fn_0054e509_elem >& std::vector< fn_0054e509_elem >::operator=( const std::vector< fn_0054e509_elem >& _X );

// HYPOTHESIS: fn_0054e509_elem is tPoliticalTensionVector (both 0x20 bytes).
// FUNCTION: STARFLEETOP 0x0054e4dc
tPoliticalTensionMatrix& tPoliticalTensionMatrix::operator=( const tPoliticalTensionMatrix& other )
{
	// The base's assignment, called directly.
	*(nDatabase::tDatabaseObject*)this = other;
	// MATCH-ONLY: the casts name the element type the assignment below is claimed with.
	*(std::vector< fn_0054e509_elem >*)&field_0x48 = *(const std::vector< fn_0054e509_elem >*)&other.field_0x48;
	field_0x58 = other.field_0x58;
	field_0x5c = other.field_0x5c;
	return *this;
}

// MATCH-ONLY: the library's vector assignment for this element type, written out as the
// instance's explicit specialization so that it has source lines here.
// FUNCTION: STARFLEETOP 0x0054e509
template<>
std::vector< fn_0054e509_elem >& std::vector< fn_0054e509_elem >::operator=( const std::vector< fn_0054e509_elem >& _X )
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
void fn_0054e509_use( std::vector< fn_0054e509_elem >& a, const std::vector< fn_0054e509_elem >& b )
{
	a = b;
}
