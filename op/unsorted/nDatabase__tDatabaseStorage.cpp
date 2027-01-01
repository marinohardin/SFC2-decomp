// Unit:      unsorted/nDatabase__tDatabaseStorage.cpp
// Functions: 0x007126d0 to 0x007126d0, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/Database/Database.h"

extern "C" int atexit( void ( __cdecl * )() );
void fn_004bd431();

namespace nDatabase
{

// FUNCTION: STARFLEETOP 0x0070b3d0
// FUNCTION: STARFLEETOP 0x007126d0
tDatabaseStorage::~tDatabaseStorage()
{
}

}

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x00712700
void fn_00712700()
{
	atexit( fn_004bd431 );
}
