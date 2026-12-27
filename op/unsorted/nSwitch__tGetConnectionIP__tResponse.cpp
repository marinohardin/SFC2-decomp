#define DATASTORE_OUT_OF_LINE_BUFFER_GET	// MATCH-ONLY: tBuffer::Get is defined below, with the original's file and line
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: StreamIn calls the game's tBuffer::Read (0x00428313)
#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: StreamIn calls the game's std::string::_Grow (0x00403dae)
#define EXCEPTION_OUT_OF_LINE_BASE_COPY	// MATCH-ONLY: the base copy constructor in the throw tables is 0x004283d4
#define EXCEPTION_OUT_OF_LINE_BOUNDS_DTOR	// MATCH-ONLY: the destructor in the throw tables is 0x005b3315
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tGetConnectionIP.h"

namespace nDataStore
{

// MATCH-ONLY: inline in the SDK's DataStoreBuffer.cpp, which its header includes; it is defined
// here so StreamIn inlines it with the original's file and line, written as the constants the exe
// holds (as Common/DataStore/DataStoreBuffer.cpp does).
inline byte tBuffer::Get( iPos getPos ) const
{
	if( getPos >= Size() )
	{
		throw except::tOutOfBounds( "tBuffer", 0, Size(), getPos, "..\\Common\\DataStore\\DataStoreBuffer.cpp", 117 );
	}

	return fBuffer[getPos];
}

// MATCH-ONLY: tBuffer::Read under a name of its own, for the read StreamIn expands; the read of
// the string's size calls the game's copy (0x00428313).
class fn_00726570_buffer : public tBuffer
{
public:
	inline void fn_read( byte* data, int32 size, iPos getPos ) const
	{
		if( getPos + size > Size() )
		{
			throw except::tOutOfBounds( "tBuffer", 0, Size(), getPos + size, "..\\Common\\DataStore\\DataStoreBuffer.cpp", 129 );
		}

		iBuffer::const_iterator start = fBuffer.begin() + getPos;
		iBuffer::const_iterator end = start + size;

		std::copy( start, end, data );
	}
};

// MATCH-ONLY: operator>>( int32u& ) and Read of tInput around it.
class fn_00726570_input : public tInput
{
public:
	inline tInput& fn_read( int32u& value )
	{
		( (const fn_00726570_buffer*)fBuffer )->fn_read( (byte*)&value, sizeof( value ), fGetPos );

		fGetPos += sizeof( value );

		return *this;
	}
};

}

// The implicit destructor, which the constructor below makes the compiler emit.
// FUNCTION: STARFLEETOP 0x007147a0 ??1tResponse@tGetConnectionIP@nSwitch@@UAE@XZ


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

// FUNCTION: STARFLEETOP 0x007261c0
nSwitch::tGetConnectionIP::tResponse::tResponse( int32 param_1, const std::string& param_2 ) :
	tStreamable( 0 ),
	m_0c( param_1 ),
	m_10( param_2 )
{
}

// FUNCTION: STARFLEETOP 0x00726570
void nSwitch::tGetConnectionIP::tResponse::StreamIn( nDataStore::tInput& input )
{
	( (nDataStore::fn_00726570_input&)input ).fn_read( (int32u&)m_0c ) >> m_10;
}
