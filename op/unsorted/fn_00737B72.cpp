// Unit:      unsorted/fn_00737B72.cpp
// Functions: 0x00737b72 to 0x00737b72, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define BAD_TYPEID_OUT_OF_LINE
#include "__non_rtti_object.h"
#include "bad_cast.h"

#include <windows.h>

char* fn_00737cbe(char* object);
const int* fn_00737cd8(char* object, const int* locator, const char* source, int offset, const char* target);
const int* fn_00737d32(char* object, const int* locator, const char* source, int offset, const char* target);
const int* fn_00737e2b(char* object, const int* locator, const char* source, int offset, const char* target);
int fn_00737f63(char* object, const int* offsets);

// The compiler's helper for dynamic_cast. The locator's +0x10 field addresses the class hierarchy,
// whose second word holds the flags: 1 for multiple inheritance, 2 for virtual inheritance.
// HYPOTHESIS: not exact because the analysis counts the __except filter and handler
// (0x00737c57, 0x00737c6b) apart and so ends the function at 0x00737c57; every instruction before
// that agrees.
// FUNCTION: STARFLEETOP 0x00737b72
extern "C" void* __cdecl __RTDynamicCast(void* object, long vfDelta, void* source, void* target, int isReference)
{
	const int* result;
	void* value;
	const int* locator;
	int offset;
	char* start;
	if (!object)
		return 0;
	__try
	{
		start = fn_00737cbe((char*)object);
		locator = (*(const int***)object)[-1];
		object = (char*)object - vfDelta;
		offset = (char*)object - start;
		if (!(((const int*)locator[4])[1] & 1))
			result = fn_00737cd8(start, locator, (const char*)source, offset, (const char*)target);
		else if (!(((const int*)locator[4])[1] & 2))
			result = fn_00737d32(start, locator, (const char*)source, offset, (const char*)target);
		else
			result = fn_00737e2b(start, locator, (const char*)source, offset, (const char*)target);
		if (result)
			value = start + fn_00737f63(start, result + 2);
		else
		{
			value = 0;
			if (isReference)
				throw bad_cast("Bad dynamic_cast!");
		}
	}
	__except (GetExceptionCode() == EXCEPTION_ACCESS_VIOLATION)
	{
		throw __non_rtti_object("Access violation - no RTTI data!");
	}
	return value;
}
