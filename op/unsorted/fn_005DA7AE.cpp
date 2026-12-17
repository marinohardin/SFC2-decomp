// Unit:      unsorted/fn_005DA7AE.cpp
// Functions: 0x005da7ae to 0x005dad90, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005da821_owner
{
public:
	bool fn_005da7ae();
	bool fn_005da7cd();
	bool fn_005da7f7();
	char fn_005da821();

	char	pad00[0x3c];
	tOptex	m_3c;
	bool	m_50;
	bool	m_51;
	bool	m_52;
	char	m_53;
};

// FUNCTION: STARFLEETOP 0x005da7ae
bool fn_005da821_owner::fn_005da7ae()
{
	m_3c.Enter();
	bool result = m_50;
	m_3c.Leave();
	return result;
}

// FUNCTION: STARFLEETOP 0x005da7cd
bool fn_005da821_owner::fn_005da7cd()
{
	m_3c.Enter();
	bool result = false;
	if (m_50 && m_52)
		result = true;
	m_3c.Leave();
	return result;
}

// FUNCTION: STARFLEETOP 0x005da7f7
bool fn_005da821_owner::fn_005da7f7()
{
	m_3c.Enter();
	bool result = false;
	if (m_50 && m_51)
		result = true;
	m_3c.Leave();
	return result;
}

// FUNCTION: STARFLEETOP 0x005da821
char fn_005da821_owner::fn_005da821()
{
	return m_53;
}
