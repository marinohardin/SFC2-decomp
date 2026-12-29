// Unit:      unsorted/tDrawHTML_0068E030.cpp
// Functions: 0x0068e030 to 0x0068e030, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define THTMLLINE_COMMON_MEMBERS	// MATCH-ONLY: see unsorted/tHTMLLine.h
#include "unsorted/tDrawHTML.h"
#include "unsorted/tRulerBreak.h"

// FUNCTION: STARFLEETOP 0x0068e030
void tDrawHTML::fn_0068e030()
{
	// MATCH-ONLY: the cast names the vector's folded members (0x00675000, 0x0068eda0) by the element
	// type the symbol table knows them under.
	( (std::vector<tCoopThread *> *)&field_04 )->push_back( (tCoopThread *)new tRulerBreak( field_14.mWidth(), 100 ) );
	fn_0068d900();
	fn_0068db60();
}
