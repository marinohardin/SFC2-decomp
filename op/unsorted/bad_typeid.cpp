// Unit:      unsorted/bad_typeid.cpp
// Functions: 0x00737a5f to 0x00737b59, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define BAD_TYPEID_OUT_OF_LINE
#include "__non_rtti_object.h"

#include <windows.h>

// FUNCTION: STARFLEETOP 0x00737a5f
bad_typeid::bad_typeid(const bad_typeid& that) : exception(that)
{
}

// The compiler's helper for typeid of a polymorphic object. The word before the vftable points to
// the complete object locator, whose +0x0c field is the type descriptor.
// HYPOTHESIS: not exact because the analysis counts the __except filter and handler (0x00737b27,
// 0x00737b3b) apart and so ends the function at 0x00737b27; every instruction before that agrees.
// FUNCTION: STARFLEETOP 0x00737a93
extern "C" void* __cdecl __RTtypeid(void* object)
{
	if (!object)
		throw bad_typeid("Attempted a typeid of NULL pointer!");
	__try
	{
		void** locator = (*(void****)object)[-1];
		if (!IsBadReadPtr(locator[3], 8))
			return locator[3];
		throw __non_rtti_object("Bad read pointer - no RTTI data!");
	}
	__except (GetExceptionCode() == EXCEPTION_ACCESS_VIOLATION)
	{
		throw __non_rtti_object("Access violation - no RTTI data!");
	}
}

// FUNCTION: STARFLEETOP 0x00737b59
bad_typeid::bad_typeid(const char* what) : exception(what)
{
}
