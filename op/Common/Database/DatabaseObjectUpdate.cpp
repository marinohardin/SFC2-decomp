// Unit:      Common/Database/DatabaseObjectUpdate.cpp
// Functions: 0x00702e70 to 0x00703670, 8 in op/UNITS.tsv
// Evidence:  sdk-member (an SDK library object compiled from this file has these functions)
// Profile:   sdk-release (harness/units.json)

#include "Common/Database/DatabaseObjectUpdate.h"

// The SDK's inline constructor of the buffer, expanded into the constructor below as in the
// original.
inline nDataStore::tBuffer::tBuffer( iBufferSize initSize )
{
	fBuffer.reserve( initSize );
}

// The SDK's inline destructor of the buffer, expanded into the destructor below as in the
// original.
inline nDataStore::tBuffer::~tBuffer()
{
}

namespace nDatabase
{

// FUNCTION: STARFLEETOP 0x00702e70
tDatabaseObjectUpdate::tDatabaseObjectUpdate()
{
}

// FUNCTION: STARFLEETOP 0x00702ef0
tDatabaseObjectUpdate::tDatabaseObjectUpdate( const tDatabaseObject& object )
{
	RecordUpdate( object );
}

// FUNCTION: STARFLEETOP 0x0054d716
// FUNCTION: STARFLEETOP 0x00702f80
tDatabaseObjectUpdate::~tDatabaseObjectUpdate()
{
}

};
