//	fn_005da821_owner.h: the 0x6c-byte object 0x005d58ee creates and 0x005d5984 deletes.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005da821_owner_h
#define fn_005da821_owner_h 1

#include <string>
#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence. The optex
// at +0x3c and the object at +0x04 match tPresence's layout.
class fn_005da821_owner
{
public:
	// HYPOTHESIS: 0x005d58ee constructs it with no argument, 0x005d5984 deletes it through slot 0.
	fn_005da821_owner();	// 0x005da53f
	virtual ~fn_005da821_owner();
	// HYPOTHESIS: 0x005d58ee passes its first three strings on and ignores any result.
	void fn_005da825( const std::string& a1, const std::string& a2, const std::string& a3 );
	bool fn_005da7ae();
	bool fn_005da7cd();
	bool fn_005da7f7();
	char fn_005da821();
	void fn_005da96b();
	void fn_005dabfa( const std::string& value );
	void fn_005dad2e( void* unused, const long* value );
	void fn_005dad5f( void* unused, const long* value );

	char	m_04[8];
	char	pad0c[0x30];
	tOptex	m_3c;
	bool	m_50;
	bool	m_51;
	bool	m_52;
	char	m_53;
	std::string	m_54;
	char	pad64[0x08];
};

#endif	// fn_005da821_owner_h
