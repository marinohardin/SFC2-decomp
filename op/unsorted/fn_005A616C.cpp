// Unit:      unsorted/fn_005A616C.cpp
// Functions: 0x005a616c to 0x005a62a8, 4 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/Switch.h"
#include "unsorted/fn_005a616c_class.h"
#include "unsorted/nStoredProcedureArguments__tReportNewsRequest.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tObject_005d27f1.h"

// FUNCTION: STARFLEETOP 0x005a616c
fn_005a616c_class& fn_005a616c_class::fn_005a616c( std::string str, int a, int b, int c, int d )
{
	fn_005a6212( str, a, b, c, d );
	return *this;
}

// FUNCTION: STARFLEETOP 0x005a61c0
fn_005a616c_class& fn_005a616c_class::fn_005a61c0( tIdiom text, int a, int b, int c, int d )
{
	fn_005a6212( text, a, b, c, d );
	return *this;
}

// HYPOTHESIS: the object fn_005d27f1 returns is tAddressMgr, whose method is called on it.
// FUNCTION: STARFLEETOP 0x005a62a8
void __stdcall fn_005a62a8( const tNewsStory& story )
{
	nStoredProcedureArguments::tReportNewsRequest request( story );
	nSwitch::tSwitch::fn_00713b20()->fn_00714020( ( (tAddressMgr*)fn_005d27f1() )->GetNewsRelayAddress().Get(), 3, &request );
}
