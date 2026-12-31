#define DATASTORE_OUT_OF_LINE_BUFFER_GET	// MATCH-ONLY: tBuffer::Get is the out-of-line copy in fn_0042A000.cpp (0x0042a31c)
// Unit:      unsorted/tCurrentTime.cpp
// Functions: 0x005c7d70 to 0x005c7e54, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tCurrentTime.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();
// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005c7d64
void fn_005c7d64()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the defaults are the settings' fallbacks: 60000 ms per turn, base year 2160 and
// the starting dates 0, 7, 25 and 100.
// FUNCTION: STARFLEETOP 0x005c7d70
tCurrentTime::tCurrentTime()
	: fField0c(-1), fField14(1), fField18(60000), fField1c(2160)
{
	fField20.fWord[0] = 0;
	fField20.fWord[1] = 7;
	fField20.fWord[2] = 25;
	fField20.fWord[3] = 100;
}

// FUNCTION: STARFLEETOP 0x005c7db6
tCurrentTime::tCurrentTime( long turn, long turnsPerYear, long milliSecondsPerTurn, long baseYear, long startingDate0, long startingDate1, long startingDate2, long startingDate3 )
	: fField0c( turn ), fField14( turnsPerYear ), fField18( milliSecondsPerTurn ), fField1c( baseYear )
{
	fField20.fWord[0] = startingDate0;
	fField20.fWord[1] = startingDate1;
	fField20.fWord[2] = startingDate2;
	fField20.fWord[3] = startingDate3;
}

// FUNCTION: STARFLEETOP 0x005c7e00
void tCurrentTime::StreamOut( nDataStore::tOutput& output ) const
{
	// HYPOTHESIS: the casts; the original calls the unsigned writer (0x00535919), the fields being signed here.
	output << (unsigned long)fField0c << (unsigned long)fField10 << (unsigned long)fField14 << (unsigned long)fField18 << (unsigned long)fField1c;
	for ( int index = 0; index < 4; index++ )
		output << (unsigned long)fField20.fWord[index];
}

// FUNCTION: STARFLEETOP 0x005c7e54
void tCurrentTime::StreamIn( nDataStore::tInput& input )
{
	input >> fField0c >> fField10 >> fField14 >> fField18 >> fField1c;
	for ( int index = 0; index < 4; index++ )
		input >> fField20.fWord[index];
}
