//	fn_005c97f4_owner.h: shared by unsorted/fn_005C9000.cpp and unsorted/fn_005CA000.cpp.

#if !defined( fn_005c97f4_owner_h )
#define fn_005c97f4_owner_h 1

#include <string>

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owner is unknown; see the member's definition in unsorted/fn_005C9000.cpp.
class fn_005c97f4_owner
{
public:
	std::string fn_005c97f4( const std::string & a1 );

	char	pad00[0x2c];
	std::string	m_2c;
	char	pad3c[0x14c - 0x3c];
	tOptex	m_14c;
};

#endif
