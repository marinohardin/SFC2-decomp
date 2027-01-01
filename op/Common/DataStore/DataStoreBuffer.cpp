#define DATASTORE_OUT_OF_LINE_BUFFER_GET
#define DATASTORE_NO_VECTOR_COPY	// MATCH-ONLY: see DataStoreBuffer.h; this file copies no byte vector
#define EXCEPTION_OUT_OF_LINE_BASE_COPY	// MATCH-ONLY: the base copy constructor in the throw tables is 0x004283d4
#define OSTREAM_DECLARED_WRITE	// MATCH-ONLY: write is called (0x0070c780), never emitted here
#include "unsorted/fn_00404b5e_ctype.h"	// MATCH-ONLY: use_facet of ctype<char> is called, never emitted here
#include "unsorted/fn_005b6086_istream.h"	// MATCH-ONLY: read, put and flush are called, never emitted here
#include "Common/DataStore/DataStoreBuffer.h"
#include <istream>
#include <ostream>

namespace nDataStore
{

// MATCH-ONLY: inline in the SDK's DataStoreBuffer.cpp at line 117; defined here so operator<<
// inlines it with its original file and line (CONVENTIONS.md section 4.4 / fn_0042A000.cpp).
inline byte tBuffer::Get( iPos getPos ) const
{
	if( getPos >= Size() )
	{
		throw except::tOutOfBounds( "tBuffer", 0, Size(), getPos, "F:\\Projects\\Taldren\\Projects\\Common\\DataStore\\DataStoreBuffer.cpp", 117 );
	}

	return fBuffer[getPos];
}

// FUNCTION: STARFLEETOP 0x0070de80
std::istream& operator>>( std::istream& inputStream, tBuffer& input )
{
	tBuffer::iBufferSize size;
	inputStream.read( (char*)&size, sizeof( size ) );

	tBuffer::iBufferSize count;
	for( count = 0; count < size && !inputStream.eof(); ++count )
	{
		byte data = inputStream.get();
		input.Put( data );
	}

	if( count != size )
	{
		throw nException::tOutOfBounds( "std::istream inputStream", 0, count, size,
			"F:\\Projects\\Taldren\\Projects\\Common\\DataStore\\DataStoreBuffer.cpp", 31 );
	}

	return inputStream;
}

// FUNCTION: STARFLEETOP 0x0070e060
std::ostream& operator<<( std::ostream& outputStream, const tBuffer& output )
{
	tBuffer::iBufferSize size = output.Size();
	outputStream.write( (const char*)&size, sizeof( size ) );

	for( iPos count = 0; count < size; ++count )
	{
		outputStream.put( output.Get( count ) );
	}

	return outputStream;
}

}
