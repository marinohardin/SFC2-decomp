// Unit:      Common/Database/DatabaseObjectUpdate.cpp
// Functions: 0x00702e70 to 0x00703670, 8 in op/UNITS.tsv
// Evidence:  sdk-member (an SDK library object compiled from this file has these functions)
// Profile:   sdk-release (harness/units.json)

#define EXCEPTION_OUT_OF_LINE_BASE_COPY	// MATCH-ONLY: the base copy constructor in the throw tables is 0x004283d4
#define EXCEPTION_OUT_OF_LINE_BOUNDS_DTOR	// MATCH-ONLY: the destructor in the throw tables is 0x005b3315
#define DATASTORE_INLINE_NUMBER_WRITE	// MATCH-ONLY: StreamOut inlines the int32u write
#define DATASTORE_BUFFER_READ_LINE	// MATCH-ONLY: StreamIn's inlined read throws with the original's line
#define DATASTORE_OUT_OF_LINE_BUFFER_GET	// MATCH-ONLY: Get is defined below with the original's line
#include "Common/Database/DatabaseObjectUpdate.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Database/DatabaseObject.h"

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

// The SDK's inline constructors, destructors and Close of the stream writer and reader, expanded into
// the record and commit functions below.
// MATCH-ONLY: they stand here because defining them above StreamOut swaps two of its register loads.
// MATCH-ONLY: validate( fBuffer ) is written out in both constructors: the original's checks carry
// line 41 of DataStoreOutput.cpp and line 43 of DataStoreInput.cpp.
inline nDataStore::tOutput::tOutput( tBuffer* buffer ) :
	fOutputFlags( fDefaultOutputFlags ),
	fCleanUpBuffer( false ),
	fBuffer( buffer )
{
	if( !fBuffer )
	{
		nException::tValidationFailed failed( "fBuffer", ".\\DataStore\\DataStoreOutput.cpp", 41 );
		failed.ReportException();
	}
}

inline nDataStore::tBuffer* nDataStore::tOutput::Close( bool cleanUpBuffer )
{
	tBuffer* buffer = NULL;
	if( fBuffer )
	{
		if( cleanUpBuffer )
		{
			delete fBuffer;
		}
		else
		{
			buffer = fBuffer;
		}
		fBuffer = NULL;
	}
	return buffer;
}

inline nDataStore::tOutput::~tOutput()
{
	Close( fCleanUpBuffer );
}

inline nDataStore::tInput::tInput( const tBuffer* buffer ) :
	fInputFlags( fDefaultInputFlags ),
	fCleanUpBuffer( false ),
	fGetPos( 0 ),
	fBuffer( buffer )
{
	if( !fBuffer )
	{
		nException::tValidationFailed failed( "fBuffer", ".\\DataStore\\DataStoreInput.cpp", 43 );
		failed.ReportException();
	}
}

inline nDataStore::tBuffer* nDataStore::tInput::Close( bool cleanUpBuffer )
{
	tBuffer* buffer = NULL;
	if( fBuffer )
	{
		if( cleanUpBuffer )
		{
			delete const_cast<tBuffer*>( fBuffer );
		}
		else
		{
			buffer = const_cast<tBuffer*>( fBuffer );
		}
		fBuffer = NULL;
	}
	return buffer;
}

namespace nDatabase
{

// FUNCTION: STARFLEETOP 0x00703450
void tDatabaseObjectUpdate::RecordUpdate( const tDatabaseObject& object )
{
	field_0c = object.GetID();
	field_1c = object.GetLockID();

	nDataStore::tOutput output( &field_20 );
	output << object;
}

// MATCH-ONLY: the two checks are validate() written out: the header still calls the members field_0c
// and field_1c, and the original's checks carry lines 72 and 73 of this file.
// FUNCTION: STARFLEETOP 0x00703530
void tDatabaseObjectUpdate::CommitUpdate( tDatabaseObject* pObject ) const
{
	if( !( field_0c == pObject->GetID() ) )
	{
		nException::tValidationFailed failed( "fDatabaseID == objectToBeUpdated->GetID()", "F:\\Projects\\Taldren\\Projects\\Common\\Database\\DatabaseObjectUpdate.cpp", 72 );
		failed.ReportException();
	}
	if( !( field_1c == pObject->GetLockID() ) )
	{
		nException::tValidationFailed failed( "fDatabaseLockID == objectToBeUpdated->GetLockID()", "F:\\Projects\\Taldren\\Projects\\Common\\Database\\DatabaseObjectUpdate.cpp", 73 );
		failed.ReportException();
	}

	nDataStore::tInput input( &field_20 );
	input >> *pObject;
}

// FUNCTION: STARFLEETOP 0x00703670
void tDatabaseObjectUpdate::CommitCopy( tDatabaseObject* pObject ) const
{
	nDataStore::tInput input( &field_20 );
	input >> *pObject;

	pObject->SetID( field_0c );
	pObject->SetLockID( field_1c );
}

};
