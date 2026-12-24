//	fn_00447d69_assign.h: std::vector<tTransporterHoldItem>::operator=.
// Evidence:  0x00447d69, the library's vector assignment for the transporter's hold items.

#if !defined( fn_00447d69_assign_h )
#define fn_00447d69_assign_h

#include <vector>
#include "unsorted/tTransporterHoldItem.h"

// MATCH-ONLY: the library's vector assignment for this element type, written out as the
// instance's explicit specialization so that its annotation names the one instance and
// every unit that emits it compiles the same copy.
// FUNCTION: STARFLEETOP 0x00447d69
template<> inline
std::vector< tTransporterHoldItem >& std::vector< tTransporterHoldItem >::operator=( const std::vector< tTransporterHoldItem >& _X )
{
	if( this == &_X )
		;
	else if( _X.size() <= size() )
	{
		// MATCH-ONLY: the library's copy( _X.begin(), _X.end(), _First ) written out; the original
		// calls the element assignment out of line in this loop and inlines it in the next branch.
		tTransporterHoldItem& (tTransporterHoldItem::*assign)( const tTransporterHoldItem& ) = &tTransporterHoldItem::operator=;
		const_iterator _L = _X.end();
		iterator _S = _First;
		const_iterator _F = _X.begin();
		for( ; _F != _L; ++_S, ++_F )
			(_S->*assign)( *_F );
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
