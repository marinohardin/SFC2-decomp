// Unit:      unsorted/fn_005FA000.cpp
// Functions: 0x005fa004 to 0x005fafd2, 31 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include <string>

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005fa6c4_owner
{
public:
	char fn_005fa6c4();

	char	pad00[0xfc];
	char	m_fc;
};

// FUNCTION: STARFLEETOP 0x005fa6c4
char fn_005fa6c4_owner::fn_005fa6c4()
{
	return m_fc;
}

// HYPOTHESIS: the owner is unknown; 0x005f93c4 builds a string from the member at +0xdc.
class fn_005fa6cb_owner
{
public:
	std::string fn_005fa6cb();
	std::string fn_005f93c4(const std::string & a1);

	char	pad00[0xdc];
	std::string	m_dc;
};

// FUNCTION: STARFLEETOP 0x005fa6cb
std::string fn_005fa6cb_owner::fn_005fa6cb()
{
	return fn_005f93c4(m_dc);
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005fa6e9_owner
{
public:
	int * fn_005fa6e9();

	char	pad00[0x13c];
	int	m_13c;
};

// FUNCTION: STARFLEETOP 0x005fa6e9
int * fn_005fa6e9_owner::fn_005fa6e9()
{
	return &m_13c;
}
