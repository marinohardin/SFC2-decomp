// Unit:      unsorted/tMetaClientNewsCtlrC__tMenuItem.cpp
// Functions: 0x005ddf76 to 0x005ddfb4, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMetaClientNewsCtlrC.h"

// HYPOTHESIS: the sixteen bytes at +0x08 are a string.
// FUNCTION: STARFLEETOP 0x005ddfb4
std::string tMetaClientNewsCtlrC::tMenuItem::fn_005ddfb4()
{
	return *reinterpret_cast<std::string *>( fUnknown08 );
}
