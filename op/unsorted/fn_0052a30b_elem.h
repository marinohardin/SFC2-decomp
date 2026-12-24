//	fn_0052a30b_elem.h: a set key stand-in of unsorted/fn_0052A000.cpp.

#ifndef fn_0052a30b_elem_h
#define fn_0052a30b_elem_h 1

// HYPOTHESIS: the tree's key type is not known; a stand-in element stands for it (0x0052a64a is its range erase).
class fn_0052a30b_elem
{
public:
	int	m_0;
	bool operator<( const fn_0052a30b_elem & other ) const { return m_0 < other.m_0; }
};

#endif
