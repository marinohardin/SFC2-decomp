// Unit:      unsorted/tDatabaseWatchdog.cpp
// Functions: 0x0057612e to 0x0057621f, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tServerWatchdog.h"

#include <typeinfo.h>

#include "unsorted/tDataBaseHandler.h"

// Name from the exe's RTTI (.?AVtDatabaseWatchdog@@, derived from tServerWatchdog). It adds no member.
class tDatabaseWatchdog : public tServerWatchdog
{
public:
	tDatabaseWatchdog();
	virtual ~tDatabaseWatchdog();
	// HYPOTHESIS: the signature of the base's pure slot 2, which 0x0057621f fills.
	virtual void	vfunction3( void );
	// HYPOTHESIS: the body in slot 2 returns the new object, which slot 1 hands back, but the base
	// declares the slot void; so it is defined here under its address.
	void*			fn_0057621f( void );
};

// FUNCTION: STARFLEETOP 0x0057612e
tDatabaseWatchdog::tDatabaseWatchdog()
	: tServerWatchdog( "Database", typeid( tDataBaseHandler ) )
{
}

// FUNCTION: STARFLEETOP 0x005761f8
// FUNCTION: STARFLEETOP 0x00576214
tDatabaseWatchdog::~tDatabaseWatchdog()
{
}

// FUNCTION: STARFLEETOP 0x0057621f
void* tDatabaseWatchdog::fn_0057621f( void )
{
	return new tDataBaseHandler;
}
