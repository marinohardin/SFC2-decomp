//	fn_00678710_iterator.h: the iterator step that the iterator's operator++( int ) at 0x00678710 expands.
// Evidence:  library (<xtree>)

#ifndef fn_00678710_iterator_h
#define fn_00678710_iterator_h 1

#include <map>
#include "unsorted/MapObject.h"	// eMapObjectType

#ifdef fn_00678710_WHOLE	// MATCH-ONLY: the operator with the step written out, for a unit that would emit the step too
template<> inline std::map<char, eMapObjectType>::_Imp::iterator std::map<char, eMapObjectType>::_Imp::iterator::operator++( int )
{
	iterator _Tmp = *this;
	if ( !_Isnil( _Right( _Ptr ) ) )
		_Ptr = _Min( _Right( _Ptr ) );
	else
	{
		_Nodeptr _P;
		while ( _Ptr == _Right( _P = _Parent( _Ptr ) ) )
			_Ptr = _P;
		if ( _Right( _Ptr ) != _P )
			_Ptr = _P;
	}
	return ( _Tmp );
}
#else
// MATCH-ONLY: the library's iterator step written inline, where op/xtree leaves it out of line:
// 0x00678710 has it expanded, in both units that use it.
template<> inline void std::map<char, eMapObjectType>::_Imp::iterator::_Inc()
{
	if ( !_Isnil( _Right( _Ptr ) ) )
		_Ptr = _Min( _Right( _Ptr ) );
	else
	{
		_Nodeptr _P;
		while ( _Ptr == _Right( _P = _Parent( _Ptr ) ) )
			_Ptr = _P;
		if ( _Right( _Ptr ) != _P )
			_Ptr = _P;
	}
}
#endif

#endif	// fn_00678710_iterator_h
