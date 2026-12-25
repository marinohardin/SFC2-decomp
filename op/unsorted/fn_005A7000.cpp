// Unit:      unsorted/fn_005A7000.cpp
// Functions: 0x005a7b9a to 0x005a7b9a, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMetaSpecLoader.h"
#include "unsorted/fn_00557dc2_owner.h"

// HYPOTHESIS: the class is not recovered; the function does not use this.
class fn_005a7b9a_class
{
public:
	void fn_005a7b9a( fn_00557dc2_owner* list, int32u id );
};

// FUNCTION: STARFLEETOP 0x005a7b9a
void fn_005a7b9a_class::fn_005a7b9a( fn_00557dc2_owner* list, int32u id )
{
	tMetaSpecLoader::tCreateShipParams params;
	params.field_14 = id;
	params.field_18 = id;
	params.field_0c = 0;
	params.field_20 = 0;
	params.field_10 = 10000;
	params.field_1c = 0x676;
	list->fn_00557dc2( (int)&params );
}
