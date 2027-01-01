// Unit:      unsorted/fn_005A616C.cpp
// Functions: 0x005a616c to 0x005a62a8, 4 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/Switch.h"
#include "unsorted/fn_005a616c_class.h"
#include "unsorted/nStoredProcedureArguments__tReportNewsRequest.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tObject_005d27f1.h"
#include "unsorted/fn_005344a3_object.h"

void __stdcall fn_005a62a8( const tNewsStory& story );

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005a6160 _$E24
fn_004bd431_Object g_005a6160_object;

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

// HYPOTHESIS: a color of zero stands for the one the settings give the story.
// MATCH-ONLY: the cast names the folded setter of the word at +0x7c (0x00534622) by its one symbol.
// FUNCTION: STARFLEETOP 0x005a6212
void fn_005a616c_class::fn_005a6212( tIdiom text, int a, int b, int c, int d )
{
	tNewsStory story( text, a, b, c, d );
	if( d == 0 )
		( (fn_005344a3_object*)&story )->fn_00534622( (fn_0053462c_entry*)story.fn_0054716f() );
	story.fn_0054710c();
	// MATCH-ONLY: 0x005a62a8 ignores the object the original loads into ecx for it, and is
	// claimed as a free function.
	union { void ( __stdcall *plain )( const tNewsStory& ); void ( fn_005a616c_class::*member )( const tNewsStory& ); } report;
	report.plain = fn_005a62a8;
	( this->*report.member )( story );
}

// HYPOTHESIS: the object fn_005d27f1 returns is tAddressMgr, whose method is called on it.
// FUNCTION: STARFLEETOP 0x005a62a8
void __stdcall fn_005a62a8( const tNewsStory& story )
{
	nStoredProcedureArguments::tReportNewsRequest request( story );
	nSwitch::tSwitch::fn_00713b20()->fn_00714020( ( (tAddressMgr*)fn_005d27f1() )->GetNewsRelayAddress().Get(), 3, &request );
}
