//	fn_005c55f8_owner.h: the object 0x005c55f8 reads under its optex.
// Evidence:  its own function (original name and file unknown)

#ifndef fn_005c55f8_owner_h
#define fn_005c55f8_owner_h 1

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owner is unknown; the optex at +0x04 guards the access below.
class fn_005c55f8_owner
{
public:
	int fn_005c55f8();

	char	pad00[0x4];
	tOptex	m_4;
	char	pad18[0x474];
	int	m_48c;
};

#endif // fn_005c55f8_owner_h
