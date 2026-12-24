// HYPOTHESIS: the tree's key type is not known; a stand-in element stands for it.
#if !defined( fn_0058ef73_elem_h )
#define fn_0058ef73_elem_h

class fn_0058ef73_elem
{
public:
	int	m_0;
	bool operator<( const fn_0058ef73_elem & other ) const { return m_0 < other.m_0; }
};

#endif
