//	unsorted/fn_005c43e2_Holder.h
//
//	The functions of this class are in unsorted/fn_005C4000.cpp.

#if !defined( fn_005c43e2_Holder_h )
#define fn_005c43e2_Holder_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owning class is not recovered; the optex sits at offset 4 and the int
// value read under the lock at offset 0x320.
class fn_005c43e2_Holder
{
public:
	int FUN_005c43e2();

	int		m00;
	tOptex	m04;
	char	pad[0x320 - 4 - sizeof(tOptex)];
	int		m320;
	int		m324;
	int		m328;
	int FUN_005c4402();
	int		m32c;
	int FUN_005c4422();
	int FUN_005c4442();
	char	pad2[0x33c - 0x330];
	int		m33c;
	int FUN_005c4482();
	int FUN_005c44a2();
	int FUN_005c44c2();
	int FUN_005c44e2(int param_1);
	int		m340;
	int		m344;
	float	m348;
	int		m34c;
	float FUN_005c450c();
	int FUN_005c4462();
};

#endif
