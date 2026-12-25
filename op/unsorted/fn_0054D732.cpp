// Unit:      unsorted/fn_0054D732.cpp
// Functions: 0x0054d732 to 0x0054d8f7, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Database/DatabaseObjectUpdate.h"
#include <vector>

// MATCH-ONLY: the original calls _Construct for this element (0x0054d5ad) out of line.
namespace std { template<> void _Construct( nDatabase::tDatabaseObjectUpdate* _P, const nDatabase::tDatabaseObjectUpdate& _V ); }

// The library's vector::operator= for bytes.
// HYPOTHESIS: the element is an unsigned char, the byte of the data store buffer's vector; the
// code shows only a one-byte plain value.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0054d732
template<> std::vector< unsigned char >& std::vector< unsigned char >::operator=( const std::vector< unsigned char >& _X )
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

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_0054d732_use( std::vector< unsigned char >& v, const std::vector< unsigned char >& other )
{
	v = other;
}

// The library's vector::reserve for this element.
// HYPOTHESIS: the element type, from its 0x38 bytes and its _Construct.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0054d837
template<> void std::vector< nDatabase::tDatabaseObjectUpdate >::reserve( size_type _N )
{
	if (capacity() < _N)
		{iterator _S = allocator.allocate(_N, (void *)0);
		_Ucopy(_First, _Last, _S);
		_Destroy(_First, _Last);
		allocator.deallocate(_First, _End - _First);
		_End = _S + _N;
		_Last = _S + size();
		_First = _S; }
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_0054d837_use( std::vector< nDatabase::tDatabaseObjectUpdate >& v, unsigned int n )
{
	v.reserve( n );
}

// The library's vector::erase of a range for this element.
// FUNCTION: STARFLEETOP 0x0054d8f7
template<> std::vector< nDatabase::tDatabaseObjectUpdate >::iterator std::vector< nDatabase::tDatabaseObjectUpdate >::erase( iterator _F, iterator _L )
{
	iterator _S = copy( _L, end(), _F );
	_Destroy( _S, end() );
	_Last = _S;
	return _F;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_0054d8f7_use( std::vector< nDatabase::tDatabaseObjectUpdate >& v )
{
	v.erase( v.begin(), v.end() );
}
