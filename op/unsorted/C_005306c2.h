//	C_005306c2.h: the record 0x0052ecf4 fills and hands to 0x005315bd.
// Evidence:  calls (original name and file unknown)

#ifndef C_005306c2_h
#define C_005306c2_h 1

#include <string>

// HYPOTHESIS: the class of this constructor is unknown: four IDs or indexes set to -1, a number
// set to 1000, a script name and four fields set to zero.
class C_005306c2
{
public:
	C_005306c2();

	int m_000;
	int m_004;
	int m_008;
	int m_00c;
	int m_010;
	std::string m_014;
	int m_024;
	int m_028;
	char m_02c;
	char m_02d;
};

#endif	// C_005306c2_h
