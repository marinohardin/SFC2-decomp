// Unit:      unsorted/fn_0072DB80.cpp
// Functions: 0x0072db80 to 0x0072de50, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// MATCH-ONLY: the entry's bytes are its buffer here, so the compiler writes its destructor.
#define FN_0072DD20_ENTRY_BUFFER
#include "Common/DataStore/DataStoreBuffer.h"
#include "unsorted/nSwitch__tMessageCache.h"

// The SDK's inline destructor of the buffer, expanded into the destructor below as in the
// original.
inline nDataStore::tBuffer::~tBuffer()
{
}

// FUNCTION: STARFLEETOP 0x0072db80 ??1fn_0072dd20_entry@@QAE@XZ

// MATCH-ONLY: never called; deleting an array takes the destructor's address, so VC6 emits the
// destructor above out of line.
void fn_0072db80_use( fn_0072dd20_entry* entries )
{
	delete[] entries;
}
