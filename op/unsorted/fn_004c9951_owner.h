//	fn_004c9951_owner.h: the class of 0x004c9951 and 0x004c9962.
// Evidence:  calls (original name and file unknown)

#ifndef fn_004c9951_owner_h
#define fn_004c9951_owner_h 1

#include "unsorted/tVarImageBtn.h"

// HYPOTHESIS: tArcButton itself, whose object 0x004d6501 calls 0x004c9951 on; 0x004c9962 uses
// tValueBtn's +0x140 and +0x144 and tVarImageBtn's slot 48.
class fn_004c9951_owner : public tVarImageBtn
{
public:
	int fn_004c9951(int a1);
	int fn_004c9962( int a1, const char *name );
};

#endif	// fn_004c9951_owner_h
