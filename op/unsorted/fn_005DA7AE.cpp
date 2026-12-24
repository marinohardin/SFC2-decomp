// Unit:      unsorted/fn_005DA7AE.cpp
// Functions: 0x005da7ae to 0x005dad90, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"
#include "unsorted/fn_005da821_owner.h"

#include <string>

// HYPOTHESIS: free function on the object at +0x04, as in unsorted/tPresence.cpp.
void fn_006b9e20( void* object );

// HYPOTHESIS: a free function on the same object; the callback's arguments are not recovered.
int fn_006b9e50( void* object, const char* name, int, void (*callback)(), void* context );
void fn_005daf1c();

// MATCH-ONLY: inline in the SDK, as in unsorted/tPresence.cpp, for 0x005da825; the header cannot
// define it while unsorted/tClientCharacter.cpp claims its out-of-line copy (0x00429a18).
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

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

// FUNCTION: STARFLEETOP 0x005da825
void fn_005da821_owner::fn_005da825( const std::string& email, const std::string& nickname, const std::string& password )
{
	tOptex::tGuard guard( &m_3c );

	m_50 = false;
	m_52 = false;

	if (password.size() >= 31 || email.size() >= 51 || nickname.size() >= 31)
		fn_005dabfa( "Email address or password too long.\n" );

	m_08 = 1;
	m_0c = email;
	m_1c = nickname;
	m_2c = password;

	int result = fn_006b9e50( m_04, email.c_str(), 0, fn_005daf1c, this );
	if (result != 0)
		fn_005dabfa( "Email address is not valid.\n" );

	guard.Leave();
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

// HYPOTHESIS: an address check: an "@" after the first character, and a "." no later than four
// from the end. It reads no this, so it is taken as a free function.
// FUNCTION: STARFLEETOP 0x005dac19
bool __stdcall fn_005dac19( const std::string& email )
{
	bool result = false;
	std::string::size_type at = email.find_first_of( "@" );
	if (at != std::string::npos && at > 0)
	{
		std::string::size_type dot = email.find_first_of( "." );
		if (dot != std::string::npos && dot <= email.size() - 4)
			result = true;
	}
	return result;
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
