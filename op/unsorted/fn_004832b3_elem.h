//	fn_004832b3_elem.h: the element of the set whose tree destructor is 0x004832b3.
// Evidence:  calls (tReconnector's member at +0x2c is such a set; original name and file unknown)

#ifndef fn_004832b3_elem_h
#define fn_004832b3_elem_h 1

#include <set>

// HYPOTHESIS: the tree's key type is not known; a stand-in element stands for it (0x00450b29 is its range erase).
class fn_004832b3_elem
{
public:
	int	m_0;
	bool operator<( const fn_004832b3_elem & other ) const { return m_0 < other.m_0; }
};

// Defined in unsorted/fn_00483000.cpp.
template<> std::_Tree<fn_004832b3_elem, fn_004832b3_elem, std::set<fn_004832b3_elem>::_Kfn, std::less<fn_004832b3_elem>, std::allocator<fn_004832b3_elem> >::~_Tree();

#endif	// fn_004832b3_elem_h
