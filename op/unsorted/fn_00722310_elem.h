//	fn_00722310_elem.h: the value of the tree whose iterators' std::_Distance is 0x00722310.
//	Used by unsorted/fn_00720000.cpp and unsorted/fn_00722000.cpp, which defines the function.

#if !defined( fn_00722310_elem_h )
#define fn_00722310_elem_h

#include <set>

// HYPOTHESIS: the tree's value type is not known; a stand-in of its size (0x8 bytes) stands for it.
class fn_00722310_elem
{
public:
	int	m_0[2];
	bool operator<( const fn_00722310_elem & other ) const { return m_0[0] < other.m_0[0]; }
};

typedef std::set<fn_00722310_elem>::_Imp fn_00722310_tree;

#endif
