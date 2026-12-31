// Unit:      unsorted/tDatabaseWatchdog.cpp
// Functions: 0x0057612e to 0x0057621f, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tServerWatchdog.h"

#include <typeinfo.h>

#include "unsorted/tDataBaseHandler.h"

#include "unsorted/tDatabaseWatchdog.h"
#include "unsorted/fn_004bd431_Object.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x00576122 _$E24
fn_004bd431_Object g_00576122_object;





// The class is in the header above; empty lines keep the line numbers.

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
