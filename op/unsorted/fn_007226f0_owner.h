//	fn_007226f0_owner.h
#if !defined( fn_007226f0_owner_h )
#define fn_007226f0_owner_h 1

#include "Common/Thread/Thread.h"

// MATCH-ONLY: tInterlockedType<long>'s conversion to long, by address: the original calls its copy
// at 0x007226f0, and VC6 expands the header's here, even when it is declared as a specialization.
class fn_007226f0_owner : public tInterlockedType< long >
{
public:
	long fn_007226f0() const;
};

#endif
