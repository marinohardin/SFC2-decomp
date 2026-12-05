// Unit:      unsorted/fn_0060D529.cpp
// Functions: 0x0060d529 to 0x0060dfab, 21 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "Tiger/tstring.h"

// HYPOTHESIS: a global vector; the element type is not recovered.
// FUNCTION: STARFLEETOP 0x0060d529
std::vector<void*> g_00c3abe8;

// HYPOTHESIS: a vector of pointers used as a stack; the element type is not recovered.
// FUNCTION: STARFLEETOP 0x0060d577
std::vector<void*> g_00c3abd0;

// HYPOTHESIS: a global vector; the element type is not recovered.
// FUNCTION: STARFLEETOP 0x0060d5c5
std::vector<void*> g_00c3abc0;

// MATCH-ONLY: the initializer list is a macro because tools/manifest.py reads a global's
// definition only as one line without braces.
#define SCRIPT_NAMES_00C3A8F0 { \
	"Fed_1Errand.scr", \
	"Kli_1ExpeditionToOrgania.scr", \
	"Rom_1FourFunerals.scr", \
	"Lyr_1AColdQuietPlace.scr", \
	"Hyd_1Midwife.scr", \
	"Gor_1ASign.scr", \
	"Fed_1Errand.scr", \
	"Kli_1ExpeditionToOrgania.scr" }

// HYPOTHESIS: 18 script file names, of which the definition gives the first eight.
// FUNCTION: STARFLEETOP 0x0060d613
tString g_00c3a8f0[18] = SCRIPT_NAMES_00C3A8F0;

// HYPOTHESIS: a 32-bit flag; only the test against zero is seen.
extern int g_00c3ac3c;

// HYPOTHESIS: a free function. The symbol table calls 0x0060d7d9 tSession::~tSession, but the
// jump to it here loads no object.
void fn_0060d7d9();
void fn_0060e135();

// FUNCTION: STARFLEETOP 0x0060d7c6
void fn_0060d7c6()
{
	if (g_00c3ac3c)
		fn_0060e135();
	else
		fn_0060d7d9();
}

// HYPOTHESIS: a 16-bit CRC step with polynomial 0x1021; parameter types from the loads.
// FUNCTION: STARFLEETOP 0x0060de50
unsigned int fn_0060de50(char c, unsigned int crc)
{
	for (int i = 0; i < 8; i++)
	{
		if (crc & 0x8000)
			crc = (crc << 1) ^ 0x1021;
		else
			crc <<= 1;
	}
	return crc ^ c;
}

void fn_0060de93(char* record);

// FUNCTION: STARFLEETOP 0x0060de73
void fn_0060de73(int index)
{
	if (index != -1 && index < 0x12)
		fn_0060de93((char*)&g_00c3a8f0[index]);
}

// HYPOTHESIS: the object last handed to fn_0060e2bf. The inlined size test is the library's
// vector, so the call to 0x00603dee is taken to be its erase (other units call it fn_00603dee).
extern void* g_00c3ac40;

void fn_0060e2bf(void* p);

// FUNCTION: STARFLEETOP 0x0060df6e
void* fn_0060df6e()
{
	void* p = 0;
	if (!g_00c3abd0.empty())
	{
		p = g_00c3abd0.back();
		g_00c3abd0.pop_back();
	}
	fn_0060e2bf(p);
	return g_00c3ac40;
}
