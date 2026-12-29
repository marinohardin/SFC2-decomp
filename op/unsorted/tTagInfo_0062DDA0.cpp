// Unit:      unsorted/tTagInfo_0062DDA0.cpp
// Functions: 0x0062dda0 to 0x0062dda0, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Tiger/tstring.h"
#include "Tiger/tTagInfo.h"

// MATCH-ONLY: never called; the call kept out of line makes VC6 emit the destructor claimed in
// the header.
#pragma inline_depth( 0 )
void fn_0062dda0_use( tTagInfo* p )
{
	p->tTagInfo::~tTagInfo();
}
#pragma inline_depth()
