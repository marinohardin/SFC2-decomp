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

// Defining the copy constructor here emits the vtable and with it the implicit destructor below.
// FUNCTION: STARFLEETOP 0x0053e53d
tCharacterScore::tCharacterScore( const tCharacterScore& other )
	: nDataStore::tStreamable( other ),
	  m_0c( other.m_0c ),
	  m_10( other.m_10 )
{
}

// The deleting destructor is emitted with the vftable.
// FUNCTION: STARFLEETOP 0x0053e583 ??_GtCharacterScore@@UAEPAXI@Z

// The implicit destructor: the original's stores no vtable, so the class declares none.
// FUNCTION: STARFLEETOP 0x0053e59f ??1tCharacterScore@@UAE@XZ
