//	fn_00452794_erase.h: the library's range erase of a vector of tHexPoint (0x00452794).

#ifndef fn_00452794_erase_h
#define fn_00452794_erase_h 1

#include <vector>

#include "unsorted/tHexPoint.h"

// MATCH-ONLY: the library's copy with the element's assignment written out, as the original
// expands it in the erase below; tHexPoint::operator= (0x005b69b0) is out of line.
inline tHexPoint* fn_00452794_copy( tHexPoint* first, tHexPoint* last, tHexPoint* dest )
{
	for( ; first != last; ++dest, ++first )
		dest->m_0c = first->m_0c, dest->m_10 = first->m_10;
	return dest;
}

// The library's vector range erase for a tHexPoint.
// MATCH-ONLY: written as a specialization so every unit's copy is this one.
// FUNCTION: STARFLEETOP 0x00452794
template<> inline std::vector< tHexPoint >::iterator std::vector< tHexPoint >::erase( iterator first, iterator last )
{
	tHexPoint* s = fn_00452794_copy( last, _Last, first );
	_Destroy( s, _Last );
	_Last = s;
	return first;
}

#endif
