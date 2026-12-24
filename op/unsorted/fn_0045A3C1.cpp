// Unit:      unsorted/fn_0045A3C1.cpp
// Functions: 0x0045a3c1 to 0x0045ad95, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tgthread.h"

#include "Tiger/tstring.h"

// HYPOTHESIS: the class is not known; its destructor destroys the two strings.
class fn_0045a3c1_owner
{
public:
	~fn_0045a3c1_owner();

	char	pad00[0x10];
	tString	field_10;
	tString	field_38;
};

// FUNCTION: STARFLEETOP 0x0045a3c1
fn_0045a3c1_owner::~fn_0045a3c1_owner()
{
	// The body is empty in the original: the compiler destroys the two members.
}

// MATCH-ONLY: exists only to make this unit emit tCoopThreadPart::Search_tCoopThreadPart
// (0x0045a7c2, claimed in Tiger/tgthread.h) out of line; not a function of the original.
tCoopThreadPart *fn_emit_0045a7c2()
{
	return BindPart( tCoopThreadPart );
}
