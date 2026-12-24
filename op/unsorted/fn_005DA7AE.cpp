// Unit:      unsorted/fn_005DA7AE.cpp
// Functions: 0x005da7ae to 0x005dad90, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"

#include <string>

// HYPOTHESIS: free function on the object at +0x04, as in unsorted/tPresence.cpp.
void fn_006b9e20( void* object );

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence. The optex
// at +0x3c and the object at +0x04 match tPresence's layout.
class fn_005da821_owner
{
public:
	bool fn_005da7ae();
	bool fn_005da7cd();
	bool fn_005da7f7();
	char fn_005da821();
	void fn_005da96b();
	void fn_005dabfa( const std::string& value );
	void fn_005dad2e( void* unused, const long* value );
	void fn_005dad5f( void* unused, const long* value );

	char	pad00[0x04];
	char	m_04[8];
	char	pad0c[0x30];
	tOptex	m_3c;
	bool	m_50;
	bool	m_51;
	bool	m_52;
	char	m_53;
	std::string	m_54;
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

// FUNCTION: STARFLEETOP 0x005da96b
void fn_005da821_owner::fn_005da96b()
{
	fn_006b9e20( m_04 );
}

// FUNCTION: STARFLEETOP 0x005dabfa
void fn_005da821_owner::fn_005dabfa( const std::string& value )
{
	m_50 = true;
	m_53 = 1;
	m_54 = value;
}

// HYPOTHESIS: the first argument is unread and the second one's type is unknown.
// FUNCTION: STARFLEETOP 0x005dad2e
void fn_005da821_owner::fn_005dad2e( void* unused, const long* value )
{
	m_3c.Enter();
	m_50 = true;
	if (*value == 0)
		m_52 = true;
	else
		m_52 = false;
	m_3c.Leave();
}

// HYPOTHESIS: the first argument is unread and the second one's type is unknown.
// FUNCTION: STARFLEETOP 0x005dad5f
void fn_005da821_owner::fn_005dad5f( void* unused, const long* value )
{
	m_3c.Enter();
	m_50 = true;
	if (*value == 0)
		m_51 = true;
	else
		m_51 = false;
	m_3c.Leave();
}
