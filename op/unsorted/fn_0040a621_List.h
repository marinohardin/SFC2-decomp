#ifndef fn_0040a621_List_h
#define fn_0040a621_List_h 1

#include "unsorted/tShipSpecs.h"
#include "unsorted/tDynamicMemoryFreeList.h"

struct fn_00402452_Record;

// HYPOTHESIS: the global list of ship types at 0x008949a0 (declared locally in other units too);
// its first and next members are read through tDynamicMemoryFreeList's slots 2 and 5.
class fn_0040a621_List : public tDynamicMemoryFreeList
{
public:
	bool dc_FindShipSpecs(const char *name, tShipSpecs *specs);
	fn_00402452_Record *dc_GetSpecsAt(int index);
	int dc_GetNamesOfMatchingSpecs(int a, int b, char *buffer, int maxCount, int elementSize);
};

#endif	// fn_0040a621_List_h
