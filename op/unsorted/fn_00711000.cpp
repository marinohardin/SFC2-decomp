// Unit:      unsorted/fn_00711000.cpp
// Functions: 0x00711020 to 0x00711170, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <memory>

#include "unsorted/fn_0074d41f_Object.h"
#include "unsorted/fn_0074d8ad_Object.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00711020
void fn_00711020()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00711030
void fn_00711030()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00711040
void fn_00711040()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00711050
void fn_00711050()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fd01; its name is not known.
// FUNCTION: STARFLEETOP 0x00711090
// FUNCTION: STARFLEETOP 0x00711080
// FUNCTION: STARFLEETOP 0x00711070
fn_0074d41f_Object g_00c7fd01;

// HYPOTHESIS: a global of an unnamed class at 0x00c7fd00; its name is not known.
// FUNCTION: STARFLEETOP 0x007110d0
// FUNCTION: STARFLEETOP 0x007110c0
// FUNCTION: STARFLEETOP 0x007110b0
fn_0074d8ad_Object g_00c7fd00;

#include "unsorted/CSymbolEngine.h"
// The class is in unsorted/CSymbolEngine.h; empty lines keep the line numbers.







// FUNCTION: STARFLEETOP 0x00711110
// FUNCTION: STARFLEETOP 0x00711100
// FUNCTION: STARFLEETOP 0x007110f0
std::auto_ptr<CSymbolEngine> fSymbolEngine;

#include "unsorted/tCompactStackPred.h"

// FUNCTION: STARFLEETOP 0x00711140
std::vector<std::string> tCallStack::tCompactStackPred::fSkipLinePhraseList;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00711170 is not defined in a unit yet.
void fn_00711170();

// FUNCTION: STARFLEETOP 0x00711160
void fn_00711160()
{
	atexit(fn_00711170);
}
