//	fn_005c5638_owner.h: the object 0x005c5638 reads under its optex.
// Evidence:  its own function (original name and file unknown)

#ifndef fn_005c5638_owner_h
#define fn_005c5638_owner_h 1

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owner is unknown; the optex at +0x04 guards the access below.
class fn_005c5638_owner
{
public:
	int fn_005c5638();

	char	pad00[0x4];
	tOptex	m_4;
	char	pad18[0x47c];
	int	m_494;
};

#endif // fn_005c5638_owner_h
