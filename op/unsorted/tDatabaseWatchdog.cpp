// Unit:      unsorted/tDatabaseWatchdog.cpp
// Functions: 0x0057612e to 0x0057621f, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tServerWatchdog.h"

#include <typeinfo.h>

class tDataBaseHandler;

// Name from the exe's RTTI (.?AVtDatabaseWatchdog@@, derived from tServerWatchdog). It adds no member.
class tDatabaseWatchdog : public tServerWatchdog
{
public:
	tDatabaseWatchdog();
	// HYPOTHESIS: the signature of the base's pure slot 2, which 0x0057621f fills.
	virtual void	vfunction3( void );
};

// FUNCTION: STARFLEETOP 0x0057612e
tDatabaseWatchdog::tDatabaseWatchdog()
	: tServerWatchdog( "Database", typeid( tDataBaseHandler ) )
{
}
