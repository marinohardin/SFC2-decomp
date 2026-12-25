// Unit:      unsorted/nDatabase__tDatabaseObject.cpp
// Functions: 0x006fc1f0 to 0x006fc450, 8 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/Database/DatabaseObject.h"
#include "Common/Log/LogStream.h"

extern "C" int atexit(void (*func)(void));

namespace nDatabase
{

// FUNCTION: STARFLEETOP 0x006fc370
const char* tDatabaseObject::SQLTableName() const
{
	nLog::error << "tDatabaseObject: There is no SQL Table Name for the base class" << nLog::report;
	throw;
}

// FUNCTION: STARFLEETOP 0x006fc3a0
const char* tDatabaseObject::SQLFieldNames() const
{
	nLog::error << "tDatabaseObject: There are no SQL Field Names for the base class" << nLog::report;
	throw;
}

}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x006fc420
void fn_006fc420()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x006fc430
void fn_006fc430()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x006fc440
void fn_006fc440()
{
	atexit(fn_004bd431);
}
