// tMissionCompleteResults (original file unknown).

#include "unsorted/tMissionCompleteResults.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include <stdlib.h>

// The destructor wrapper registered below, claimed in tListBox_News.cpp.
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431;
// no code names the object or its class.
// FUNCTION: STARFLEETOP 0x0053cc79
void fn_0053cc79()
{
	atexit( fn_004bd431 );
}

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
