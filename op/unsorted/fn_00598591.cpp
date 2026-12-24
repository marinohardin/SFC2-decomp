// Unit:      unsorted/fn_00598591.cpp
// Functions: 0x00598591 to 0x005986fe, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Database/DatabaseObjectUpdate.h"
#include <vector>

// MATCH-ONLY: the original calls _Construct for this element (0x0054d5ad) out of line.
namespace std { template<> void _Construct( nDatabase::tDatabaseObjectUpdate* _P, const nDatabase::tDatabaseObjectUpdate& _V ); }

// The library's vector::operator= for database object updates.
// HYPOTHESIS: the element type, from its 0x38 bytes.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x005986fe
template<> std::vector< nDatabase::tDatabaseObjectUpdate >& std::vector< nDatabase::tDatabaseObjectUpdate >::operator=( const std::vector< nDatabase::tDatabaseObjectUpdate >& _X )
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
void fn_005986fe_use( std::vector< nDatabase::tDatabaseObjectUpdate >& v, const std::vector< nDatabase::tDatabaseObjectUpdate >& other )
{
	v = other;
}
