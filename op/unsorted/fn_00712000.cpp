// Unit:      unsorted/fn_00712000.cpp
// Functions: 0x00712370 to 0x00712670, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/Exceptions/BaseException.h"

// The class is in unsorted/nDatabase__tAccessViolationOnNonLockedObject.h; empty lines keep the line numbers.
#include "unsorted/nDatabase__tAccessViolationOnNonLockedObject.h"









// FUNCTION: STARFLEETOP 0x00712670
nDatabase::tAccessViolationOnNonLockedObject::tAccessViolationOnNonLockedObject( const char* pDescription, const char* pFile, int32 lineNumber )
	: nException::tBaseException( "Access violation on non locked object", pFile, lineNumber ),
	  field_14( pDescription )
{
}
