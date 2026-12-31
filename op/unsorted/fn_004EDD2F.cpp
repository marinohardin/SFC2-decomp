#include <stdlib.h>

#include "Tiger/tvectormath.h"

extern const double g_007a9918;
extern const float g_007a9920;
extern const float g_007a9924;
extern float g_007969c0;	// 5.0f
extern const float g_007969b0;
extern const float g_007961cc;
extern const float g_007961b4;
extern const float g_007a0924;
extern const float g_007a0ab8;
extern const float g_007961b0;
extern const float g_00799ed0;
extern const float g_007a08f8;

void fn_004bd431();
float fn_004edd2f(float value);

// HYPOTHESIS: the atexit registration of a global; 0x004bd431 is its destructor wrapper.
// FUNCTION: STARFLEETOP 0x004edc68
void fn_004edc68()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: an identity matrix (the name other units use).
// FUNCTION: STARFLEETOP 0x004edc79
tMatrix gMatrix_0092f7e8;

// HYPOTHESIS: a double global; its use is not known.
// FUNCTION: STARFLEETOP 0x004edc90
double g_0092f7e0 = 1.0 / g_007a9918;

// HYPOTHESIS: a float global; its use is not known.
// FUNCTION: STARFLEETOP 0x004edca4
float g_0092f7dc = 1.0f / g_007a9920;

// HYPOTHESIS: a float global; its use is not known.
// FUNCTION: STARFLEETOP 0x004edcb8
float g_0092f7d8 = 1.0f - g_007a9920;

// HYPOTHESIS: a float global; its use is not known.
// FUNCTION: STARFLEETOP 0x004edccc
float g_0092f7d4 = 1.0f / g_0092f7d8;

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no brace or parenthesis.
#define g_0092f830_VALUE { fn_004edd2f(0.0f), fn_004edd2f(g_007961cc), fn_004edd2f(g_007961cc), fn_004edd2f(g_007a0ab8) }
// HYPOTHESIS: the disruptor bolt's texture coordinates (u, v, u, v); one initializer stores them all.
// FUNCTION: STARFLEETOP 0x004edce0
float g_0092f830[4] = g_0092f830_VALUE;

// FUNCTION: STARFLEETOP 0x004edd2f
float fn_004edd2f(float value)
{
	return value * 0.0078125f;
}

#define g_0092f840_VALUE { fn_004edd2f(0.0f), fn_004edd2f(g_007a0924), fn_004edd2f(g_007961cc), fn_004edd2f(g_007961b4) }
// HYPOTHESIS: the disruptor burst's texture coordinates (u, v, u, v); one initializer stores them all.
// FUNCTION: STARFLEETOP 0x004edd3f
float g_0092f840[4] = g_0092f840_VALUE;

#define g_0092f850_VALUE { \
	{ fn_004edd2f(0.0f), fn_004edd2f(g_007a08f8), fn_004edd2f(g_00799ed0), fn_004edd2f(g_007961b0) }, \
	{ fn_004edd2f(g_007961b0), fn_004edd2f(g_007a08f8), fn_004edd2f(g_007a08f8), fn_004edd2f(g_007961b0) }, \
	{ fn_004edd2f(g_007961b4), fn_004edd2f(g_007a08f8), fn_004edd2f(g_007a0924), fn_004edd2f(g_007961b0) }, \
	{ fn_004edd2f(g_007a0ab8), fn_004edd2f(g_007a08f8), fn_004edd2f(g_007961cc), fn_004edd2f(g_007961b0) }, \
	{ fn_004edd2f(0.0f), fn_004edd2f(g_00799ed0), fn_004edd2f(g_00799ed0), fn_004edd2f(0.0f) }, \
	{ fn_004edd2f(g_007961b0), fn_004edd2f(g_00799ed0), fn_004edd2f(g_007a08f8), fn_004edd2f(0.0f) }, \
	{ fn_004edd2f(g_007961b4), fn_004edd2f(g_00799ed0), fn_004edd2f(g_007a0924), fn_004edd2f(0.0f) }, \
	{ fn_004edd2f(g_007a0ab8), fn_004edd2f(g_00799ed0), fn_004edd2f(g_007961cc), fn_004edd2f(0.0f) } }
// HYPOTHESIS: the disruptor muzzle flash's texture coordinates (u, v, u, v), one set for each of its
// eight frames; one initializer stores them all.
// FUNCTION: STARFLEETOP 0x004edd93
float g_0092f850[8][4] = g_0092f850_VALUE;

// HYPOTHESIS: half the length of the disruptor bolt.
// FUNCTION: STARFLEETOP 0x004ee003
float g_0092f7d0 = g_007969c0 * g_007a9924;

// HYPOTHESIS: a float (tFx_Disruptor copies it to the base's float).
// FUNCTION: STARFLEETOP 0x004ee01b
float g_0092f7cc = g_007969b0 * g_007a9924;

// HYPOTHESIS: half the width of the burst at the disruptor bolt's middle.
// FUNCTION: STARFLEETOP 0x004ee033
float g_0092f7c8 = g_007969b0 * g_007a9924;
