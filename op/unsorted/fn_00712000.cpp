// Unit:      unsorted/fn_00712000.cpp
// Functions: 0x00712370 to 0x00712670, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/Exceptions/BaseException.h"

// Name and base from the exe's RTTI, vftable 0x007bb4dc: every virtual is the base's.
namespace nDatabase { class tAccessViolationOnNonLockedObject : public nException::tBaseException
	{
	public:
		tAccessViolationOnNonLockedObject( const char* pDescription, const char* pFile, int32 lineNumber );

	protected:
		const char* field_14;	// the constructor's first argument
	};
}

// FUNCTION: STARFLEETOP 0x00712670
nDatabase::tAccessViolationOnNonLockedObject::tAccessViolationOnNonLockedObject( const char* pDescription, const char* pFile, int32 lineNumber )
	: nException::tBaseException( "Access violation on non locked object", pFile, lineNumber ),
	  field_14( pDescription )
{
}
