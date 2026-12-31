// Unit:      unsorted/tCompressedPosition_0054E0AF.cpp
// Functions: 0x0054e0af to 0x0054e0af, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/tCompressedPosition.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x0054e0a3
void fn_0054e0a3() { atexit( fn_004bd431 ); }

// FUNCTION: STARFLEETOP 0x0054e0af
void tCompressedPosition::StreamOut( nDataStore::tOutput& output ) const
{
	output << (int32u)m_0c << (int32u)m_10;
}
