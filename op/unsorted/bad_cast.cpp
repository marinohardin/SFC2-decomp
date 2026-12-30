// Unit:      unsorted/bad_cast.cpp
// Functions: 0x00737c89 to 0x00737ca6, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "exception.h"

// The C runtime's class.
class bad_cast : public exception
{
public:
	bad_cast(const char* const& what);
	bad_cast(const bad_cast& that);
};

// FUNCTION: STARFLEETOP 0x00737c89
bad_cast::bad_cast(const char* const& what) : exception(what)
{
}

// FUNCTION: STARFLEETOP 0x00737ca6
bad_cast::bad_cast(const bad_cast& that) : exception(that)
{
}
