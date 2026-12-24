// Unit:      unsorted/fn_0040A000.cpp
// Functions: 0x0040a5f5 to 0x0040a9ca, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

// HYPOTHESIS: the owner is unknown; it holds an array of strings at +0x66c.
class fn_0040a941_owner
{
public:
	void fn_0040a941(short a1, std::string a2);
	std::string fn_0040a98a(short a1);

	char	pad00[0x66c];
	std::string	m_66c[1];
};

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0040a6c3_owner
{
public:
	void fn_0040a6c3(int a1);

	char	pad00[0x10];
	int	m_10;
};

// FUNCTION: STARFLEETOP 0x0040a6c3
void fn_0040a6c3_owner::fn_0040a6c3(int a1)
{
	m_10 = a1;
}

// FUNCTION: STARFLEETOP 0x0040a941
void fn_0040a941_owner::fn_0040a941(short a1, std::string a2)
{
	m_66c[a1].assign( a2 );
}

// FUNCTION: STARFLEETOP 0x0040a98a
std::string fn_0040a941_owner::fn_0040a98a(short a1)
{
	return m_66c[a1];
}
