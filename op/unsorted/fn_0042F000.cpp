// Unit:      unsorted/fn_0042F000.cpp
// Functions: 0x0042f0f0 to 0x0042f121, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tModel0.h"

// HYPOTHESIS: the destructor tModel0.h declares for the member tModel0 holds at +0x2c.
// FUNCTION: STARFLEETOP 0x0042f100
fn_0042f100_Member::~fn_0042f100_Member()
{
    if (field_04)
        delete field_04;
    if (field_0c)
        delete field_0c;
}
