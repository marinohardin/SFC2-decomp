//	fn_00727170_assign.h
//
//	MATCH-ONLY: the byte vector's assignment as the switch's units expand it: in the constructors of
//	the packet (0x00727170) and of the message cache's entry (0x0072d4e0).
#if !defined( fn_00727170_assign_h )
#define fn_00727170_assign_h

#include <vector>
#include "Common/BaseTypes.h"

// MATCH-ONLY: serves 0x00727170. The original's linker folded the vectors' _Destroy into
// 0x006dfe40, which the symbol table knows by another element type; this names it by that type.
class fn_00727170_words : public std::vector< int16u >
{
	friend class std::vector< byte >;
};

// MATCH-ONLY: the library's assignment of the byte vector, written out so that its last _Destroy
// is called by the name above. It is inline and the constructors expand it.
template<> inline std::vector< byte >& std::vector< byte >::operator=( const std::vector< byte >& _X )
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
		((fn_00727170_words*)this)->_Destroy( (int16u*)_First, (int16u*)_Last );
		allocator.deallocate( _First, _End - _First );
		_First = allocator.allocate( _X.size(), (void*)0 );
		_Last = _Ucopy( _X.begin(), _X.end(), _First );
		_End = _Last;
	}
	return *this;
}

#endif
