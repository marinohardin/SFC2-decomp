// Unit:      Common/Database/DatabaseObjectUpdate.cpp
// Functions: 0x00702e70 to 0x00703670, 8 in op/UNITS.tsv
// Evidence:  sdk-member (an SDK library object compiled from this file has these functions)
// Profile:   sdk-release (harness/units.json)

#define EXCEPTION_OUT_OF_LINE_BASE_COPY	// MATCH-ONLY: the base copy constructor in the throw tables is 0x004283d4
#define DATASTORE_INLINE_NUMBER_WRITE	// MATCH-ONLY: StreamOut inlines the int32u write
#define DATASTORE_BUFFER_READ_LINE	// MATCH-ONLY: StreamIn's inlined read throws with the original's line
#define DATASTORE_OUT_OF_LINE_BUFFER_GET	// MATCH-ONLY: Get is defined below with the original's line
#include "Common/Database/DatabaseObjectUpdate.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/Exceptions/Validate.h"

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

// MATCH-ONLY: inline in the SDK's DataStoreBuffer.cpp at line 117; defined here so the stream
// functions below inline it with its original file and line.
inline byte nDataStore::tBuffer::Get( iPos getPos ) const
{
	if( getPos >= Size() )
	{
		throw except::tOutOfBounds( "tBuffer", 0, Size(), getPos, ".\\DataStore\\DataStoreBuffer.cpp", 117 );
	}

	return fBuffer[getPos];
}

// The SDK's inline stream operators for a whole buffer, expanded into the stream functions below.
inline nDataStore::tOutput& nDataStore::tOutput::operator<<( const tBuffer& buffer )
{
	int32u size = buffer.Size();
	Write( (const byte*)&size, sizeof( size ) );

	for( int32u i = 0; i < size; i++ )
	{
		Put( buffer.Get( i ) );
	}

	return *this;
}

inline nDataStore::tInput& nDataStore::tInput::operator>>( tBuffer& buffer )
{
	int32u size = 0;
	Read( (byte*)&size, sizeof( size ) );

	for( int32u i = 0; i < size; i++ )
	{
		buffer.Put( Get() );
	}

	return *this;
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

// HYPOTHESIS: the code is the original's; it differs only in the name of one call, the byte vector's
// _Destroy, which the original's linker folded into 0x006dfe40, known under other element types.
// FUNCTION: STARFLEETOP 0x00703010
void tDatabaseObjectUpdate::StreamOut( nDataStore::tOutput& output ) const
{
	// MATCH-ONLY: validate( fDatabaseID.IsValid() ) written out: the header still calls the member
	// field_0c, and the original's check carries line 46 of this file.
	if( !field_0c.IsValid() )
	{
		nException::tValidationFailed failed( "fDatabaseID.IsValid()", "F:\\Projects\\Taldren\\Projects\\Common\\Database\\DatabaseObjectUpdate.cpp", 46 );
		failed.ReportException();
	}

	output << field_0c << field_1c << field_20;
}

// FUNCTION: STARFLEETOP 0x007032a0
void tDatabaseObjectUpdate::StreamIn( nDataStore::tInput& input )
{
	input >> field_0c >> field_1c >> field_20;
}

};
