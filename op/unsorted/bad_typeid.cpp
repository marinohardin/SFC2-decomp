// Unit:      unsorted/bad_typeid.cpp
// Functions: 0x00737a5f to 0x00737b59, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define BAD_TYPEID_OUT_OF_LINE
#include "bad_typeid.h"

// FUNCTION: STARFLEETOP 0x00737a5f
bad_typeid::bad_typeid(const bad_typeid& that) : exception(that)
{
}

// FUNCTION: STARFLEETOP 0x00737b59
bad_typeid::bad_typeid(const char* what) : exception(what)
{
}
