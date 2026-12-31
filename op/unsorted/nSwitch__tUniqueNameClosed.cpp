// Unit:      unsorted/nSwitch__tUniqueNameClosed.cpp
// Functions: 0x0072e7b0 to 0x0072e820, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/nSwitch__tUniqueNameClosed.h"

// FUNCTION: STARFLEETOP 0x0072e7b0
nSwitch::tUniqueNameClosed::tUniqueNameClosed()
{
}

// The deleting destructor, which the vftable holds; the compiler generates it.
// HYPOTHESIS: every byte agrees; the difference is the name of the destructor it calls (0x00723040),
// which the symbol table still lists as a std::pair's.
// FUNCTION: STARFLEETOP 0x0072e800 ??_GtUniqueNameClosed@nSwitch@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x0072e820
nSwitch::tUniqueNameClosed::tUniqueNameClosed( const tUniqueName& name )
	: field_0c( name )
{
}
