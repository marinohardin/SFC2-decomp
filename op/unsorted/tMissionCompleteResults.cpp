// tMissionCompleteResults (original file unknown).

#include "unsorted/tMissionCompleteResults.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"

// FUNCTION: STARFLEETOP 0x0053cc85
tMissionCompleteResults::tMissionCompleteResults()
{
}

// MATCH-ONLY: written out of line to carry the deleting destructor's claim. The empty body is the
// class's destructor (the teardown of m_20, m_0c and the base).
// FUNCTION: STARFLEETOP 0x0053ccd0
// FUNCTION: STARFLEETOP 0x0053ccec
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

// FUNCTION: STARFLEETOP 0x0053cd54
void tMissionCompleteResults::StreamIn( nDataStore::tInput& input )
{
	// MATCH-ONLY: the cast, as in StreamOut.
	fn_0053cdcb( input >> *(nDataStore::tStreamable*)&m_0c, m_20 );
}
