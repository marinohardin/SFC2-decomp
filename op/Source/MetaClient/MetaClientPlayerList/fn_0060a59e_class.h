//	fn_0060a59e_class.h: the object 0x00607d61 returns, as this unit sees it; shared with the unit of 0x0060a59e.

#if !defined( fn_0060a59e_class_h )
#define fn_0060a59e_class_h

#include "Switch/Switch.h"

// HYPOTHESIS: the object 0x00607d61 returns; other units declare it locally under other names
// and no shared header exists yet. Only the getter this function validates is declared.
class fn_0060a59e_class
{
public:
	nSwitch::tAddress* dc_GetChatPanel();
};

#endif // fn_0060a59e_class_h
