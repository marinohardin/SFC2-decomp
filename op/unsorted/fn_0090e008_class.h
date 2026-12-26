//	fn_0090e008_class.h
//
//	The object at 0x0090e008, shared by the units that shut it down.
//
#if !defined( fn_0090e008_class_h )
#define fn_0090e008_class_h

#include <vector>

class fn_005e8f25_object;
class fn_005d46d3_element;
class fn_005d46d3_object;

// HYPOTHESIS: the object at 0x0090e008; its class and name are not known. The members are placed
// by 0x005d46d3, which stops everything the object runs; their meanings are guesses.
class fn_0090e008_class
{
public:
	void fn_005d46d3();
	fn_005e8f25_object *fn_005e8f25();

	char	pad00[0x4];
	std::vector< fn_005d46d3_element* >	m_04;
	char	pad14[0x8];
	bool	m_1c;
	bool	m_1d;	// m_34 is still to be given to the switch's 0x00714150
	char	pad1e[0x12];
	fn_005d46d3_object*	m_30;
	int		m_34;
};

extern fn_0090e008_class *g_0090e008;

#endif
