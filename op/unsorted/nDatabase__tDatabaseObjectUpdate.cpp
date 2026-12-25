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

// The game's out-of-line copy of the library's vector copy constructor (<vector>) for the data
// store buffer's bytes.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0054d6c7
template<> std::vector< byte >::vector( const std::vector< byte >& _X )
	: allocator( _X.allocator )
{
	_First = allocator.allocate( _X.size(), (void *)0 );
	_Last = _Ucopy( _X.begin(), _X.end(), _First );
	_End = _Last;
}
