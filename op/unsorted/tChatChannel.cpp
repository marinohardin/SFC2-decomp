#define DATASTORE_OUT_OF_LINE_WRITE	// MATCH-ONLY: the string write is the out-of-line copy in tClientCharacter.cpp (0x0042a116)
#include "Common/DataStore/DataStoreOutput.h"
#define DATASTORE_OUT_OF_LINE_READ_STRING	// MATCH-ONLY: the string read is the out-of-line copy in fn_0042A000.cpp (0x0042a397)
#include "Common/DataStore/DataStoreInput.h"
#define TCHATCHANNEL_DESTRUCTOR	// MATCH-ONLY: the destructor is the copy of 0x0055d636
#include "unsorted/tChatChannel.h"
// FUNCTION: STARFLEETOP 0x0055d699
tChatChannel::tChatChannel( const tChatChannel& other )
	: tStreamable( other ), m_0c( other.m_0c ), m_1c( other.m_1c )
{
}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005c8d99
void fn_005c8d99()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005c8da5
tChatChannel::tChatChannel()
{
}

// FUNCTION: STARFLEETOP 0x005c8df9
tChatChannel::tChatChannel( const std::string& param_1, const std::string& param_2 )
	: m_0c( param_1 ), m_1c( param_2 )
{
}

// FUNCTION: STARFLEETOP 0x005c8e7a
void tChatChannel::StreamOut( nDataStore::tOutput& output ) const
{
	output << m_0c << m_1c;
}

// FUNCTION: STARFLEETOP 0x005c8e95
void tChatChannel::StreamIn( nDataStore::tInput& input )
{
	input >> m_0c >> m_1c;
}
