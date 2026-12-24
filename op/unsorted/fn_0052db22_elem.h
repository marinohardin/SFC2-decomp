//	fn_0052db22_elem.h: the 0x30-byte element of the vector that 0x0052db22 destroys.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0052db22_elem_h
#define fn_0052db22_elem_h 1

#include <string>

// HYPOTHESIS: the owner and the callees are unknown; the members follow 0x0052e176.
class fn_0052db22_elem
{
public:
	void fn_0052e1cd();
	fn_0052db22_elem & fn_0052e176(const fn_0052db22_elem & other);

	int		m_00;
	int		m_04;
	int		m_08;
	int		m_0c;
	int		m_10;
	std::string	m_14;
	int		m_24;
	int		m_28;
	char	m_2c;
	char	m_2d;
};

#endif	// fn_0052db22_elem_h
