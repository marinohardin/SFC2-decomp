// Unit:      unsorted/fn_00604930.cpp
// Functions: 0x00604930 to 0x00604e08, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// The class is in unsorted/fn_00604930_object.h; empty lines keep the line numbers.
#include "unsorted/fn_00604930_object.h"











// FUNCTION: STARFLEETOP 0x00604930
fn_00604930_object::~fn_00604930_object()
{
}

#include "unsorted/tLiveHelpTopic.h"
#include "unsorted/tHelpSettings.h"

void fn_005d80e0( void * );

// FUNCTION: STARFLEETOP 0x0060496a
void tHelpSettings::fn_0060496a()
{
	fn_0060497b();
	// MATCH-ONLY: the empty body at 0x005d80e0, called as a member (the object in ecx) under its
	// table name; a __fastcall cast makes the build jump to it.
	typedef void (tHelpSettings::*fn_005d80e0_Call)();
	union
	{
		void (*function)( void * );
		fn_005d80e0_Call member;
	} callee;
	callee.function = fn_005d80e0;
	(this->*callee.member)();
}

// FUNCTION: STARFLEETOP 0x00604e08
tLiveHelpTopic::tLiveHelpTopic( std::string param_1, std::string param_2, tCallback<long>* callback,
	long param_4 ) :
	tHelpTopic( param_1, param_2 ),
	m24( callback ),
	m28( param_4 )
{
}
