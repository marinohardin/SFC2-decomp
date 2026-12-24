// Unit:      unsorted/nDatabase__tDatabaseObjectUpdate.cpp
// Functions: 0x0054d61d to 0x0054d716, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Database/DatabaseObjectUpdate.h"

namespace nDatabase
{

// FUNCTION: STARFLEETOP 0x0054d61d
tDatabaseObjectUpdate::tDatabaseObjectUpdate( const tDatabaseObjectUpdate& update )
	: nDataStore::tStreamable( update ), field_0c( update.field_0c ), field_1c( update.field_1c ), field_20( update.field_20 )
{
}

};
