#ifndef fn_0040a621_List_h
#define fn_0040a621_List_h 1

#include "unsorted/tShipSpecs.h"

// HYPOTHESIS: the global list of ship types at 0x008949a0 (declared locally in other units too).
class fn_0040a621_List
{
public:
	bool fn_0040a621(const char *name, tShipSpecs *specs);
};

#endif	// fn_0040a621_List_h
