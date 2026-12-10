#include "Common/DataStore/DataStoreBuffer.h"

#include <istream>

namespace nDataStore
{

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

}
