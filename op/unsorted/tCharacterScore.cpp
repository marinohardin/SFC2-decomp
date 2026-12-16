//	tCharacterScore.cpp: tCharacterScore's streaming.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tCharacterScore.h"

#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"

// FUNCTION: STARFLEETOP 0x0053c5bf
void tCharacterScore::StreamOut( nDataStore::tOutput& output ) const
{
	output << (int32u)m_0c << m_10;
}

// FUNCTION: STARFLEETOP 0x0053c5da
void tCharacterScore::StreamIn( nDataStore::tInput& input )
{
	input >> m_0c >> m_10;
}
