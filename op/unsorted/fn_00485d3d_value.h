//	fn_00485d3d_value.h: the value whose destructor is 0x00485d3d.

#ifndef fn_00485d3d_value_h
#define fn_00485d3d_value_h 1

// HYPOTHESIS: the tree's value type is not known; a stand-in whose destructor is at 0x00485d3d
// stands for it. Its size and its order are not shown by this function.
class fn_00485d3d_value
{
public:
	~fn_00485d3d_value();
	bool operator<( const fn_00485d3d_value & other ) const { return m_0 < other.m_0; }

	int	m_0;
};

#endif
