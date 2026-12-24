// Unit:      unsorted/nException__tValidationFailed.cpp
// Functions: 0x006fd7e0 to 0x006fd7e0, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/Exceptions/Validate.h"

namespace nException
{

// FUNCTION: STARFLEETOP 0x006fd7e0
tValidationFailed::tValidationFailed( const char* expression, const char* file, int32 lineNumber )
	: tBaseException( "Validate", file, lineNumber ),
	  fExpression( expression )
{
}

};
