// unsorted/fn_005da821_owner.h

#if !defined( fn_005da821_owner_h )
#define fn_005da821_owner_h

#include "Common/Thread/Optex.h"

#include <string>

// HYPOTHESIS: the argument of the member 0x005dac76, which reads only the text at +0x08.
struct fn_005dac76_argument
{
	char	pad00[0x08];
	const char*	m_08;
};

// HYPOTHESIS: the argument of the member 0x005dad90, which reads only the field at +0x38.
struct fn_005dad90_argument
{
	char	pad00[0x38];
	int	m_38;
};

// HYPOTHESIS: tPresence (unsorted/tPresence.h) under the name these members were claimed with:
// its constructor (0x005da53f) calls 0x005dabfa on itself, and the layouts agree.
class fn_005da821_owner
{
public:
	// HYPOTHESIS: 0x005d58ee constructs it with no argument, 0x005d5984 deletes it through slot 0.
	fn_005da821_owner();	// 0x005da53f
	virtual ~fn_005da821_owner();
	bool fn_005da7ae();
	bool fn_005da7cd();
	bool fn_005da7f7();
	char fn_005da821();
	void fn_005da825( const std::string& email, const std::string& nickname, const std::string& password );
	void fn_005da96b();
	void fn_005da976( const std::string& email, const std::string& password, const std::string& nickname );
	void fn_005dabfa( const std::string& value );
	bool fn_005dac19( const std::string& email );
	void fn_005dac76( void* unused, const fn_005dac76_argument* value );
	void fn_005dad2e( void* unused, const long* value );
	void fn_005dad5f( void* unused, const long* value );
	void fn_005dad90( void* unused, const fn_005dad90_argument* value );

	char	m_04[4];
	int	m_08;
	std::string	m_0c;
	std::string	m_1c;
	std::string	m_2c;
	tOptex	m_3c;
	bool	m_50;
	bool	m_51;
	bool	m_52;
	char	m_53;
	std::string	m_54;
	char	pad64[0x08];
};

#endif
