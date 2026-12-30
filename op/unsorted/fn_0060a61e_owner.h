//	fn_0060a61e_owner.h: the class 0x0060a61e is claimed on.

#ifndef fn_0060a61e_owner_h
#define fn_0060a61e_owner_h 1

#include <map>

class tMetaClientNewsPanel;
class tMetaClientPanel;

// HYPOTHESIS: the owner is unknown; a map of panels at +0x1f0 is searched for key 2, the news panel.
class fn_0060a61e_owner
{
public:
	tMetaClientNewsPanel * dc_GetNewsPanel();

	char	pad00[0x1f0];
	std::map< int, tMetaClientPanel * >	m_1f0;
};

#endif	// fn_0060a61e_owner_h
