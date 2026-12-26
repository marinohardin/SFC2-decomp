//	fn_0053e0e7_assign.h: the assignment of a vector of database IDs.
// Evidence:  0x0053e0e7, the library's vector assignment for nDatabase::tID.

#if !defined( fn_0053e0e7_assign_h )
#define fn_0053e0e7_assign_h

#include <algorithm>
#include <vector>
#include "Common/Database/DatabaseID.h"
#include "Common/DateAndTime.h"

// MATCH-ONLY: the library's vector assignment for nDatabase::tID, written out as an
// inline specialization so that every unit that emits it compiles the same copy. The casts name
// the element's assignment as tDateAndTime's, the same bytes folded at 0x0053e29e.
// FUNCTION: STARFLEETOP 0x0053e0e7
template<>
inline std::vector< nDatabase::tID >& std::vector< nDatabase::tID >::operator=( const std::vector< nDatabase::tID >& _X )
{
	if( this == &_X )
		;
	else if( _X.size() <= size() )
	{
		iterator _S = (iterator)std::copy( (const tDateAndTime*)_X.begin(), (const tDateAndTime*)_X.end(), (tDateAndTime*)_First );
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

#endif
