//	fn_005fa6f0_owner.h: the object whose word at +0x88 0x005fa6f0 uses.
// Evidence:  its own function (original class unknown)

#ifndef fn_005fa6f0_owner_h
#define fn_005fa6f0_owner_h 1

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owner is unknown; the optex at +0x16c guards the word at +0x88. The argument
// is not used.
class fn_005fa6f0_owner
{
public:
	void fn_005fa6f0(int a1);

	char	pad00[0x88];
	int	m_88;
	char	pad8c[0xe0];
	tOptex	m_16c;
};

#endif // fn_005fa6f0_owner_h
