// Unit:      unsorted/fn_004FD000.cpp
// Functions: 0x004fd339 to 0x004fd339, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tObject_0040ce21.h"

#include "unsorted/tFx_Mauler.h"
extern const float g_007961b0;
extern const float g_007961b4;
extern const float g_007961cc;
extern const float g_00799ed0;
extern const float g_007a08f8;
extern const float g_007a0924;
extern const float g_007a0ab8;
float fn_004edd2f(float value);

// HYPOTHESIS: a factory that builds the effect and, once, a report object.
// FUNCTION: STARFLEETOP 0x004fd339
tFx_Mauler *fn_004fd339()
{
	static tObject_0040ce21 report("To be, or not to be");
	return new tFx_Mauler;
}

// The exit destructor of `report`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004fd395 _$E2

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no brace or parenthesis.
#define g_00946298_VALUE { \
	{ fn_004edd2f(0.0f), fn_004edd2f(g_007a08f8), fn_004edd2f(g_00799ed0), fn_004edd2f(g_007961b0) }, \
	{ fn_004edd2f(0.0f), fn_004edd2f(g_007a08f8), fn_004edd2f(g_00799ed0), fn_004edd2f(g_007961b0) }, \
	{ fn_004edd2f(g_007961b0), fn_004edd2f(g_007a08f8), fn_004edd2f(g_007a08f8), fn_004edd2f(g_007961b0) }, \
	{ fn_004edd2f(g_007961b0), fn_004edd2f(g_007a08f8), fn_004edd2f(g_007a08f8), fn_004edd2f(g_007961b0) }, \
	{ fn_004edd2f(g_007961b4), fn_004edd2f(g_007a08f8), fn_004edd2f(g_007a0924), fn_004edd2f(g_007961b0) }, \
	{ fn_004edd2f(g_007961b4), fn_004edd2f(g_007a08f8), fn_004edd2f(g_007a0924), fn_004edd2f(g_007961b0) }, \
	{ fn_004edd2f(g_007a0ab8), fn_004edd2f(g_007a08f8), fn_004edd2f(g_007961cc), fn_004edd2f(g_007961b0) }, \
	{ fn_004edd2f(g_007a0ab8), fn_004edd2f(g_007a08f8), fn_004edd2f(g_007961cc), fn_004edd2f(g_007961b0) }, \
	{ fn_004edd2f(0.0f), fn_004edd2f(g_00799ed0), fn_004edd2f(g_00799ed0), fn_004edd2f(0.0f) }, \
	{ fn_004edd2f(0.0f), fn_004edd2f(g_00799ed0), fn_004edd2f(g_00799ed0), fn_004edd2f(0.0f) }, \
	{ fn_004edd2f(g_007961b0), fn_004edd2f(g_00799ed0), fn_004edd2f(g_007a08f8), fn_004edd2f(0.0f) }, \
	{ fn_004edd2f(g_007961b0), fn_004edd2f(g_00799ed0), fn_004edd2f(g_007a08f8), fn_004edd2f(0.0f) }, \
	{ fn_004edd2f(g_007961b4), fn_004edd2f(g_00799ed0), fn_004edd2f(g_007a0924), fn_004edd2f(0.0f) }, \
	{ fn_004edd2f(g_007961b4), fn_004edd2f(g_00799ed0), fn_004edd2f(g_007a0924), fn_004edd2f(0.0f) }, \
	{ fn_004edd2f(g_007a0ab8), fn_004edd2f(g_00799ed0), fn_004edd2f(g_007961cc), fn_004edd2f(0.0f) }, \
	{ fn_004edd2f(g_007a0ab8), fn_004edd2f(g_00799ed0), fn_004edd2f(g_007961cc), fn_004edd2f(0.0f) } }
// HYPOTHESIS: the mauler muzzle flash's texture coordinates (u, v, u, v), one set for each of its
// sixteen frames; one initializer stores them all.
// FUNCTION: STARFLEETOP 0x004fd39b
float g_00946298[16][4] = g_00946298_VALUE;
