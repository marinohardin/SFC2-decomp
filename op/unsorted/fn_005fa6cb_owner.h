//	fn_005fa6cb_owner.h: the object whose string at +0xdc 0x005fa6cb and 0x005f93c4 use.
// Evidence:  its own functions (original class unknown)

#ifndef fn_005fa6cb_owner_h
#define fn_005fa6cb_owner_h 1

#include <string>
#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owner is unknown; 0x005f93c4 builds a string from the member at +0xdc.
namespace nChat { class tServerInfo; }

class fn_005fa6cb_owner
{
public:
	std::string fn_005fa6cb();
	std::string fn_005f93c4(const std::string & a1);
	// HYPOTHESIS: stores the server description at +0x08 under the optex at +0x16c.
	void fn_005f94ca(const nChat::tServerInfo & a1);
	// HYPOTHESIS: stores the string at +0xbc under the same optex.
	void fn_005f9514(const std::string & a1);
	// HYPOTHESIS: the members below are this class's by the string at +0x78, the connection at
	// +0x88, the map at +0x114 and the optex at +0x16c; no caller is known.
	std::string fn_005f908d(const std::string & a1);
	std::string fn_005f90ae(const std::string & a1);
	// HYPOTHESIS: whether the client may enter the channel named; 0x005f9933 tests a byte.
	bool fn_005f916d(const std::string & a1);
	long fn_005f935d(long a1);
	void fn_005f9767();
	void fn_005f97b2();
	void fn_005f9933(const std::string & a1);
	void fn_005f9a21(const std::string & a1);
	void fn_005f9f9b(const std::string & a1, int a2);

	char	pad00[0xdc];
	std::string	m_dc;
	char	padec[0x16c - 0xec];
	tOptex	m_16c;
};

#endif // fn_005fa6cb_owner_h
