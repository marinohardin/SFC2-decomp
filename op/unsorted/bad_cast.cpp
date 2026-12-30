// Unit:      unsorted/bad_cast.cpp
// Functions: 0x00737c89 to 0x00737ca6, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "bad_cast.h"









// FUNCTION: STARFLEETOP 0x00737c89
bad_cast::bad_cast(const char* const& what) : exception(what)
{
}

// FUNCTION: STARFLEETOP 0x00737ca6
bad_cast::bad_cast(const bad_cast& that) : exception(that)
{
}
