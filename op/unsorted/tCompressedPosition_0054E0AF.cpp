// Unit:      unsorted/tCompressedPosition_0054E0AF.cpp
// Functions: 0x0054e0af to 0x0054e0af, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/tCompressedPosition.h"

// FUNCTION: STARFLEETOP 0x0054e0af
void tCompressedPosition::StreamOut( nDataStore::tOutput& output ) const
{
	output << (int32u)m_0c << (int32u)m_10;
}
