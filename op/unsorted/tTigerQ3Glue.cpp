// Unit:      unsorted/tTigerQ3Glue.cpp
// Functions: 0x00672b00 to 0x00672b40, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tTigerQ3Glue.h"

class c_00c68c24_Object;
extern c_00c68c24_Object *g_p00c68c24;

// FUNCTION: STARFLEETOP 0x00672b20
// FUNCTION: STARFLEETOP 0x00672b40
tTigerQ3Glue::~tTigerQ3Glue()
{
	if ( (void*)g_p00c68c24 == this )
		g_p00c68c24 = 0;
}
