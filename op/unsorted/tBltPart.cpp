// Unit:      unsorted/tBltPart.cpp
// Functions: 0x006738e0 to 0x00673920, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define TBLTPART_FN_006738F0
#define TVIEW3DEXT_LUMINANCE
#include "unsorted/tTigerQ3BltPart.h"
#include "unsorted/tView3DExt.h"
#include "unsorted/tHTMLLine.h"

// FUNCTION: STARFLEETOP 0x006738e0
unsigned char tView3DExt::mEnableLuminanceTexturing( unsigned char enable )
{
	return 0;
}

// FUNCTION: STARFLEETOP 0x006738f0
unsigned char tBltPart::fn_006738f0( int, int, int, int, int, int )
{
	return 0;
}

// FUNCTION: STARFLEETOP 0x00673900
bool tHTMLLine::vfunction2()
{
	return false;
}

// MATCH-ONLY: never called; it makes VC6 emit 0x00673910 out of line and its deleting destructor,
// claimed on the inline definition in the header.
#pragma inline_depth(0)
void fn_00673910_emit( tBltPart* p )
{
	p->tBltPart::~tBltPart();
}
#pragma inline_depth()
