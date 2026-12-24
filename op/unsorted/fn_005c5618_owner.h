//	fn_005c5618_owner.h: the object 0x005c5618 reads under its optex.
// Evidence:  its own function (original name and file unknown)

#ifndef fn_005c5618_owner_h
#define fn_005c5618_owner_h 1

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owner is unknown; the optex at +0x04 guards the access below.
class fn_005c5618_owner
{
public:
	int fn_005c5618();

	char	pad00[0x4];
	tOptex	m_4;
	char	pad18[0x478];
	int	m_490;
};

#endif // fn_005c5618_owner_h
