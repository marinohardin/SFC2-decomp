//	fn_00719a70_optex.h
//
//	MATCH-ONLY: the SDK library's own copy of tOptex::Leave (0x00719a70) under a name of its own. The
//	game's copy (0x004297fa) has the SDK's name, and one name stands for one address. It adds nothing
//	to tOptex.
#if !defined( fn_00719a70_optex_h )
#define fn_00719a70_optex_h

#include "Common/Thread/Optex.h"

class fn_00719a70_optex : public tOptex
{
public:
	void fn_00719a70();
};

#endif
