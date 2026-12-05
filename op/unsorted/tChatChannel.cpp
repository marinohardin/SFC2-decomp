#define DATASTORE_OUT_OF_LINE_WRITE	// MATCH-ONLY: the string write is the out-of-line copy in tClientCharacter.cpp (0x0042a116)
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/tChatChannel.h"

// FUNCTION: STARFLEETOP 0x005c8e7a
void tChatChannel::StreamOut( nDataStore::tOutput& output ) const
{
	output << m_0c << m_1c;
}
