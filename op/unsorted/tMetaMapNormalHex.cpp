// Unit:      unsorted/tMetaMapNormalHex.cpp
// Functions: 0x005e4789 to 0x005e4892, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMetaMapControl.h"

// HYPOTHESIS: the point at +0x4c, which 0x005e4882 stores as one dword over m_4c and m_4e.
// FUNCTION: STARFLEETOP 0x005e488e
const tPoint &tMetaMapNormalHex::fn_005e488e()
{
	return *(const tPoint *)&m_4c;
}
