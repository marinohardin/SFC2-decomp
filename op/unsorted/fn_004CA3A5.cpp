// Unit:      unsorted/fn_004CA3A5.cpp
// Functions: 0x004ca3a5 to 0x004ca3a5, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tCaptureGauge.h"

// HYPOTHESIS: the return type; the object pointer is left in eax on both paths.
// FUNCTION: STARFLEETOP 0x004ca3a5
tCaptureGauge *fn_004ca3a5()
{
	return new tCaptureGauge;
}
