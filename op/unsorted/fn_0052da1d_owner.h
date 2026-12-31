//	fn_0052da1d_owner.h: the stand-in class of 0x0052da1d.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0052da1d_owner_h
#define fn_0052da1d_owner_h 1

#include <string>

// HYPOTHESIS: the owner is unknown; the string at +0x24 is read with c_str() (0x0079564c is std::string's _Nullstr).
class fn_0052da1d_owner
{
public:
	const char * fn_0052da1d();

	char	pad00[0x24];
	std::string	m_24;
};

#endif	// fn_0052da1d_owner_h
