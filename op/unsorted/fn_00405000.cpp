// Unit:      unsorted/fn_00405000.cpp
// Functions: 0x0040503b to 0x00405fdf, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include <locale>
#include <errno.h>

#include "unsorted/fn_004055d4_do_get.h"

// The do_get overloads (0x004055d4, 0x0040567e, 0x00405728) are in unsorted/fn_004055d4_do_get.h; empty lines keep the line numbers.




















































// MATCH-ONLY: never called; the vftable it needs makes VC6 emit the do_get overloads above out of
// line. HYPOTHESIS: in the original use_facet's new num_get did so.
std::locale::facet* fn_004055d4_Emit()
{
    return new std::num_get<char, fn_004055d4_Iter>;
}
