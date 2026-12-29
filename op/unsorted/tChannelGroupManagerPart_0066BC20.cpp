// Unit:      unsorted/tChannelGroupManagerPart_0066BC20.cpp
// Functions: 0x0066bc20 to 0x0066bcbc, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)
#include "unsorted/tChannelGroupManagerPart.h"

// FUNCTION: STARFLEETOP 0x0066bc20
iTruth tChannelGroupManagerPart::Test_tChannelGroupManagerPart( void )
{
    try { tChannelGroupManagerPart *test = tChannelGroupManagerPart::Search_tChannelGroupManagerPart(); }
    catch (tPartBindingException) { return kFalse; }
    return kTrue;
}
