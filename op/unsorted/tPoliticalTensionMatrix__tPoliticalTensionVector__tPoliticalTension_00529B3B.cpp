// Unit:      unsorted/tPoliticalTensionMatrix__tPoliticalTensionVector__tPoliticalTension_00529B3B.cpp
// Functions: 0x00529b3b to 0x00529b3b, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define DATASTORE_OUT_OF_LINE_READ_INT32U
#include "unsorted/tPoliticalTensionMatrix.h"

// HYPOTHESIS: the third member is a float; the linker folded its reader onto the int32u one
// (0x00535998).
// FUNCTION: STARFLEETOP 0x00529b3b
void tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension::fn_00529b3b( nDataStore::tInput& input )
{
	input >> field_0xc >> field_0x10 >> (int32u&)field_0x14;
}
