//	fn_004832b3_elem.h: the element of a library set.
// Evidence:  shape (original name and file unknown)

#ifndef fn_004832b3_elem_h
#define fn_004832b3_elem_h 1

#include <set>

#include "unsorted/fn_004d1fcf_owner.h"

// HYPOTHESIS: the tree's key type is not known; a stand-in element stands for it (0x00450b29 is its range erase).
class fn_004832b3_elem
{
public:
	int	m_0;
	bool operator<( const fn_004832b3_elem & other ) const { return m_0 < other.m_0; }
};

// Defined in unsorted/fn_00483000.cpp.
template<> std::_Tree<fn_004832b3_elem, fn_004832b3_elem, std::set<fn_004832b3_elem>::_Kfn, std::less<fn_004832b3_elem>, std::allocator<fn_004832b3_elem> >::~_Tree();

// Defined in unsorted/fn_0045092A.cpp.
template<> void std::_Tree<fn_004832b3_elem, fn_004832b3_elem, std::set<fn_004832b3_elem>::_Kfn, std::less<fn_004832b3_elem>, std::allocator<fn_004832b3_elem> >::_Erase( _Nodeptr );

// The library's range erase, which the destructor calls. unsorted/fn_0045092A.cpp emits the exe's copy.
// MATCH-ONLY: written as an inline specialization so that every unit's copy calls the shared
// single-element erase by its claimed name.
// FUNCTION: STARFLEETOP 0x00450b29
template<> inline std::_Tree<fn_004832b3_elem, fn_004832b3_elem, std::set<fn_004832b3_elem>::_Kfn, std::less<fn_004832b3_elem>, std::allocator<fn_004832b3_elem> >::iterator std::_Tree<fn_004832b3_elem, fn_004832b3_elem, std::set<fn_004832b3_elem>::_Kfn, std::less<fn_004832b3_elem>, std::allocator<fn_004832b3_elem> >::erase( iterator _F, iterator _L )
{
	if ( size() == 0 || _F != begin() || _L != end() )
	{
		while ( _F != _L )
			( (fn_004d1fcf_owner *)this )->fn_004d1d6f( ( (fn_004d1fcf_owner::iterator &)_F )++ );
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

#endif	// fn_004832b3_elem_h
