// tMetaLocationSpec: declarations of this class (original file unknown).
// The SDK's MissionMatchLocation.h declares this class; only the members the rebuilt
// functions need are declared yet.
#pragma once

#if !defined( tMetaLocationSpec_h )
#define tMetaLocationSpec_h

#include "port/types.h"
#include "Common/DataStore/Streamable.h"

// RTTI names the object constructed at 0x00529a4f. Its StreamOut at 0x00529b18
// writes the three consecutive longs through tOutput::operator<<.
class tMetaLocationSpec : public nDataStore::tStreamable
{
public:
	tMetaLocationSpec();
	tMetaLocationSpec( const tMetaLocationSpec& aMetaLocationSpec );
	tMetaLocationSpec& operator= ( const tMetaLocationSpec& aMetaLocationSpec );
	tMetaLocationSpec( int32 range, int32 who, int32 object );

	virtual	void StreamOut( nDataStore::tOutput& output ) const;
	virtual	void StreamIn( nDataStore::tInput& input );

	int32 fRange;
	int32 fLocationWhoHexFlags;
	int32 fLocationObjectFlags;
};

#endif
