// Unit:      unsorted/fn_00539000.cpp
// Functions: 0x005390a6 to 0x00539189, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>
#include "unsorted/tMetaMapHex.h"

// HYPOTHESIS: the allocator of tMetaMapHex at 0x00c38498; its name is not known.
// FUNCTION: STARFLEETOP 0x005390bc
// FUNCTION: STARFLEETOP 0x005390b0
// FUNCTION: STARFLEETOP 0x005390a6
tClassAllocator< tMetaMapHex > g_00c38498;






// HYPOTHESIS: the values read once from the HexValues settings by tMetaMapHex::tMetaMapHex; their names are not known.
// FUNCTION: STARFLEETOP 0x005390f9
// FUNCTION: STARFLEETOP 0x005390ed
// FUNCTION: STARFLEETOP 0x005390d0
std::vector< long > tMetaMapHex::g_00c38488;

// FUNCTION: STARFLEETOP 0x00539147
// FUNCTION: STARFLEETOP 0x0053913b
// FUNCTION: STARFLEETOP 0x0053911e
std::vector< long > tMetaMapHex::g_00c38470;

// FUNCTION: STARFLEETOP 0x00539195
// FUNCTION: STARFLEETOP 0x00539189
// FUNCTION: STARFLEETOP 0x0053916c
std::vector< float > tMetaMapHex::g_00c38460;
