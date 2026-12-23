#define DATASTORE_OUT_OF_LINE_WRITE	// MATCH-ONLY: the string write is the out-of-line copy in tClientCharacter.cpp (0x0042a116)
#include "Common/DataStore/DataStoreOutput.h"
#define DATASTORE_OUT_OF_LINE_READ_STRING	// MATCH-ONLY: the string read is the out-of-line copy in fn_0042A000.cpp (0x0042a397)
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/tChatChannel.h"

// FUNCTION: STARFLEETOP 0x0055d699
tChatChannel::tChatChannel( const tChatChannel& other )
	: tStreamable( other ), m_0c( other.m_0c ), m_1c( other.m_1c )
{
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
