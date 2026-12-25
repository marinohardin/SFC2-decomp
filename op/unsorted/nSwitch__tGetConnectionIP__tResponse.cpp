#define DATASTORE_OUT_OF_LINE_BUFFER_GET	// MATCH-ONLY: tBuffer::Get is defined below, with the original's file and line
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is defined below, with the original's file and line
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tGetConnectionIP.h"

namespace nDataStore
{

// MATCH-ONLY: both are inline in the SDK's DataStoreBuffer.cpp, which its header includes; they
// are defined here so StreamIn inlines them with the original's file and lines, written as the
// constants the exe holds (as Common/DataStore/DataStoreBuffer.cpp does for Get).
inline byte tBuffer::Get( iPos getPos ) const
{
	if( getPos >= Size() )
	{
		throw except::tOutOfBounds( "tBuffer", 0, Size(), getPos, "..\\Common\\DataStore\\DataStoreBuffer.cpp", 117 );
	}

	return fBuffer[getPos];
}

inline void tBuffer::Read( byte* data, int32 size, iPos getPos ) const
{
	if( getPos + size > Size() )
	{
		throw except::tOutOfBounds( "tBuffer", 0, Size(), getPos + size, "..\\Common\\DataStore\\DataStoreBuffer.cpp", 129 );
	}

	iBuffer::const_iterator start = fBuffer.begin() + getPos;
	iBuffer::const_iterator end = start + size;

	std::copy( start, end, data );
}

}

// FUNCTION: STARFLEETOP 0x00726160
nSwitch::tGetConnectionIP::tResponse::tResponse() :
	tStreamable( 0 )
{
}

// FUNCTION: STARFLEETOP 0x007261a0
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member; tResponse declares no destructor, so the compiler's own
// (0x007147a0, which has no source line either) is called, then the object is deleted when
// bit 0 of the flag is set.
nSwitch::tGetConnectionIP::tResponse* nSwitch::tGetConnectionIP::tResponse::scalar_deleting_destructor( unsigned char flags )
{
	this->tResponse::~tResponse();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x00726570
void nSwitch::tGetConnectionIP::tResponse::StreamIn( nDataStore::tInput& input )
{
	input >> (int32u&)m_0c >> m_10;
}
