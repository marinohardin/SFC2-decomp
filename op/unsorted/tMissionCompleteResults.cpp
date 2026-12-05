// tMissionCompleteResults (original file unknown).

#include "unsorted/tMissionCompleteResults.h"
#include "Common/DataStore/DataStoreOutput.h"

// MATCH-ONLY: written out of line to carry the deleting destructor's claim. The empty body is the
// class's destructor: it compiled to all 74 bytes of the original's at 0x0053ccec (the teardown
// of m_20, m_0c and the base). That address is not claimed here yet.
// FUNCTION: STARFLEETOP 0x0053ccd0
tMissionCompleteResults::~tMissionCompleteResults()
{
}

// FUNCTION: STARFLEETOP 0x0053cd36
void tMissionCompleteResults::StreamOut( nDataStore::tOutput& output ) const
{
	// MATCH-ONLY: the cast; tHexPoint is a tStreamable in the exe, and tHexPoint.h does not
	// declare that base yet.
	fn_0053cd72( output << *(const nDataStore::tStreamable*)&m_0c, m_20 );
}
