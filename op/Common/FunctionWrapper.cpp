// Unit:      Common/FunctionWrapper.cpp
// Functions: 0x0070fb90 to 0x0070fc70, 2 in op/UNITS.tsv
// Evidence:  sdk-member (an SDK library object compiled from this file has these functions)
// Profile:   sdk-release (harness/units.json)

#define XSTRING_OUT_OF_LINE_COPY_BUFFER	// MATCH-ONLY: _Copy of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_TIDY	// MATCH-ONLY: _Tidy of basic_string is called, never emitted here
#include <string>
namespace nFunctionWrapper
{
// FUNCTION: STARFLEETOP 0x0070fb90
std::string GetExceptionCallstack()
{
	return "";
}
}

extern "C" int atexit( void ( __cdecl * )() );
void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x0070fc70
void fn_0070fc70()
{
	atexit( fn_004bd431 );
}
