//	fn_0072d3b0_elem.h: the element of the tree whose iterators' std::_Distance is 0x0072d3b0.

#ifndef fn_0072d3b0_elem_h
#define fn_0072d3b0_elem_h 1

#include <set>

// HYPOTHESIS: the tree's value type is not known; a stand-in of its size (0x4c bytes) stands for it.
class fn_0072d3b0_elem
{
public:
	int	m_0[19];
	bool operator<( const fn_0072d3b0_elem & other ) const { return m_0[0] < other.m_0[0]; }
};

typedef std::set<fn_0072d3b0_elem>::_Imp fn_0072d3b0_tree;

#endif	// fn_0072d3b0_elem_h
