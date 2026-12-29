// Unit:      unsorted/tShipSpecManager_00407C92.cpp
// Functions: 0x00407c92 to 0x00407c92, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tShipSpecManager.h"
#include "unsorted/fn_004021d1_Checksum.h"

// FUNCTION: STARFLEETOP 0x00407c92
tShipSpecManager::tShipSpecManager()
{
	field_0x14 = 0;
	fn_004021d1_Checksum *checksum = new fn_004021d1_Checksum;
	field_0x18 = (tObject *)checksum;
	checksum->m04 = -1;
}
