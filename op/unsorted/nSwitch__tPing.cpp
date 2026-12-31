// Unit:      unsorted/nSwitch__tPing.cpp
// Functions: 0x00726d00 to 0x00726d70, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/nSwitch__tPing.h"

// The deleting destructor of the ping, which its vftable holds; the compiler generates it.
// HYPOTHESIS: every byte agrees; the difference is the name of the destructor it calls (0x00714a40),
// which the symbol table still lists as a std::pair's.
// FUNCTION: STARFLEETOP 0x00726ce0 ??_GtPing@nSwitch@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x00726d00
nSwitch::tPing::tPing()
{
}

// The includes sit here so the line records of the constructor stay as they are.
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"

// FUNCTION: STARFLEETOP 0x00726d50
void nSwitch::tPing::StreamOut( nDataStore::tOutput& output ) const
{
	output << field_0c;
}

// FUNCTION: STARFLEETOP 0x00726d70
void nSwitch::tPing::StreamIn( nDataStore::tInput& input )
{
	input >> field_0c;
}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x00726db0
void fn_00726db0()
{
	atexit( fn_004bd431 );
}
