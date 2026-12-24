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

	char	pad00[0xdc];
	std::string	m_dc;
	char	padec[0x16c - 0xec];
	tOptex	m_16c;
};

#endif // fn_005fa6cb_owner_h
