//	fn_0052a2d3_elem.h: a set key stand-in of unsorted/fn_0052A000.cpp.

#ifndef fn_0052a2d3_elem_h
#define fn_0052a2d3_elem_h 1

#include <set>

#include "unsorted/fn_00424ea9_map.h"

// HYPOTHESIS: the tree's key type is not known; a stand-in element stands for it (0x0052a574 is its range erase).
class fn_0052a2d3_elem
{
public:
	int	m_0;
	bool operator<( const fn_0052a2d3_elem & other ) const { return m_0 < other.m_0; }
};

// The library's range erase, which the destructor calls. unsorted/fn_0052A000.cpp emits the exe's copy.
// MATCH-ONLY: written as an inline specialization so that every unit's copy calls the shared
// single-element erase by its claimed name.
// FUNCTION: STARFLEETOP 0x0052a574
template<> inline std::_Tree<fn_0052a2d3_elem, fn_0052a2d3_elem, std::set<fn_0052a2d3_elem>::_Kfn, std::less<fn_0052a2d3_elem>, std::allocator<fn_0052a2d3_elem> >::iterator std::_Tree<fn_0052a2d3_elem, fn_0052a2d3_elem, std::set<fn_0052a2d3_elem>::_Kfn, std::less<fn_0052a2d3_elem>, std::allocator<fn_0052a2d3_elem> >::erase( iterator _F, iterator _L )
{
	if ( size() == 0 || _F != begin() || _L != end() )
	{
		while ( _F != _L )
			( (fn_00424ea9_map *)this )->fn_0060ac82( ( (fn_00424ea9_map::iterator &)_F )++ );
		return ( _F );
	}
	else
	{
		_Erase( _Root() );
		_Root() = _Nil, _Size = 0;
		_Lmost() = _Head, _Rmost() = _Head;
		return ( begin() );
	}
}

#endif
