// Unit:      unsorted/nDataStore__tStreamable__tObjectIDInfo.cpp
// Functions: 0x006f9760 to 0x006f9760, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)
#define XSTRING_OUT_OF_LINE_FREEZE	// MATCH-ONLY: _Freeze of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: _Grow of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_TIDY	// MATCH-ONLY: _Tidy of basic_string is called, never emitted here
#include "Common/DataStore/Streamable.h"

// MATCH-ONLY: never called; a throw by value makes VC6 emit tObjectIDInfo's implicit copy
// constructor (0x006f9760) out of line.
void fn_006f9760_use( const nDataStore::tStreamable::tObjectIDInfo& source )
{
	throw source;
}

// The implicit copy constructor.
// FUNCTION: STARFLEETOP 0x006f9760 ??0tObjectIDInfo@tStreamable@nDataStore@@QAE@ABV012@@Z
