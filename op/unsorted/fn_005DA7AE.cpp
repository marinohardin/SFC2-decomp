// Unit:      unsorted/fn_005DA7AE.cpp
// Functions: 0x005da7ae to 0x005dad90, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"
#include "unsorted/fn_005da821_owner.h"
#include "unsorted/tPresence.h"

#include "unsorted/fn_00402fe2_sstream.h"
#include <string>

// HYPOTHESIS: free function on the object at +0x04, as in unsorted/tPresence.cpp.
void fn_006b9e20( void* object );

struct fn_006b9c80_object;
int fn_006b9c80( fn_006b9c80_object** handle );

// HYPOTHESIS: a free function on the same object; the callback's arguments are not recovered.
int fn_006b9e50( void* object, const char* name, int, void (*callback)(), void* context );
void fn_005daf1c( void* handle, const fn_005dad90_argument* value, void* context );
int fn_006b9d90( void* object, const char* nickname, const char* email, const char* password, int, int, void (*callback)(), void* context );
void fn_005daf0a( void* handle, const long* value, void* context );
int fn_006b9d00( void* object, const char*, const char*, const char*, int, int, void (*callback)(), void* context );
void fn_005daef8( void* handle, const long* value, void* context );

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

	int result = fn_006b9e50( m_04, email.c_str(), 0, (void (*)())fn_005daf1c, this );
	if (result != 0)
		fn_005dabfa( "Email address is not valid.\n" );

	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005da96b
void fn_005da821_owner::fn_005da96b()
{
	fn_006b9e20( m_04 );
}

// FUNCTION: STARFLEETOP 0x005da976
void fn_005da821_owner::fn_005da976( const std::string& email, const std::string& password, const std::string& nickname )
{
	tOptex::tGuard guard( &m_3c );

	m_51 = false;
	m_52 = false;

	if (nickname.size() >= 31)
		fn_005dabfa( "Nickname is too long.\n" );
	else if (email.size() >= 51)
		fn_005dabfa( "Email address is too long.\n" );
	else if (password.size() >= 31)
		fn_005dabfa( "Password is too long.\n" );
	else if (nickname.size() == 0)
		fn_005dabfa( "You must enter a nickname.\n" );
	else if (password.size() == 0)
		fn_005dabfa( "You must enter a password.\n" );
	// MATCH-ONLY: never true, and the compiler drops it. The original skips one unwind state here
	// (6), as a dropped branch with a string temporary does; its test and text are not recovered.
	else if (email.size() < 0)
		fn_005dabfa( "Email address does not appear to be valid.\n" );
	else if (fn_005dac19( email ))
	{
		int result = fn_006b9d90( m_04, nickname.c_str(), email.c_str(), password.c_str(), 1, 0, (void (*)())fn_005daf0a, this );
		if (result != 0)
			fn_005dabfa( "Unable to create account.  Please try again later.\n" );
	}
	else
		fn_005dabfa( "Email address does not appear to be valid.\n" );

	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005dabfa
void fn_005da821_owner::fn_005dabfa( const std::string& value )
{
	m_50 = true;
	m_53 = 1;
	m_54 = value;
}

// HYPOTHESIS: an address check: an "@" after the first character, and a "." no later than four
// from the end. It reads no this; 0x005da976 sets ecx to its own this for the call.
// FUNCTION: STARFLEETOP 0x005dac19
bool fn_005da821_owner::fn_005dac19( const std::string& email )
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

// FUNCTION: STARFLEETOP 0x005dac76
void fn_005da821_owner::fn_005dac76( void* unused, const fn_005dac76_argument* value )
{
	tOptex::tGuard guard( &m_3c );
	{
		std::stringstream stream;
		stream << value->m_08 << "\n";
		fn_005dabfa( stream.str() );
	}
	guard.Leave();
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

// HYPOTHESIS: the first argument is unread; of the second only the field at +0x38 is known.
// FUNCTION: STARFLEETOP 0x005dad90
void fn_005da821_owner::fn_005dad90( void* unused, const fn_005dad90_argument* value )
{
	if (value->m_38 == 1)
	{
		if (m_08 == 1)
		{
			int result = fn_006b9d00( m_04, m_2c.c_str(), m_0c.c_str(), m_1c.c_str(), 1, 0, (void (*)())fn_005daef8, this );
			if (result != 0)
			{
				if (result == 2)
					fn_005dabfa( "Invalid email/password combo.\n" );
				else
					fn_005dabfa( "Unable to connect.  Please try again later.\n" );
			}
		}
	}
	else
		fn_005dabfa( "The email supplied is not valid.\n" );
}

// The callback that the constructor (0x005da53f) gives the object at +0x68.
// FUNCTION: STARFLEETOP 0x005daed9
void tPresence::fn_005daed9( unsigned long context )
{
	fn_006b9c80( (fn_006b9c80_object**)m04 );
}

// The callbacks that the members above give the calls they start; the context is the object.
// FUNCTION: STARFLEETOP 0x005daee6
void fn_005daee6( void* handle, const fn_005dac76_argument* value, void* context )
{
	((fn_005da821_owner*)context)->fn_005dac76( handle, value );
}

// FUNCTION: STARFLEETOP 0x005daef8
void fn_005daef8( void* handle, const long* value, void* context )
{
	((fn_005da821_owner*)context)->fn_005dad2e( handle, value );
}

// FUNCTION: STARFLEETOP 0x005daf0a
void fn_005daf0a( void* handle, const long* value, void* context )
{
	((fn_005da821_owner*)context)->fn_005dad5f( handle, value );
}

// FUNCTION: STARFLEETOP 0x005daf1c
void fn_005daf1c( void* handle, const fn_005dad90_argument* value, void* context )
{
	((fn_005da821_owner*)context)->fn_005dad90( handle, value );
}
