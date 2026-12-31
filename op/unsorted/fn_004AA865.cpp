// Unit:      unsorted/fn_004AA865.cpp
// Functions: 0x004aa865 to 0x004aa875, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "Tiger/tstring.h"

// HYPOTHESIS: a global tMatrix at 0x009186f0; its name is not known.
// FUNCTION: STARFLEETOP 0x004aa838
// FUNCTION: STARFLEETOP 0x004aa849
tMatrix g_009186f0;

// HYPOTHESIS: a global tString at 0x009186c8; its name is not known.
// FUNCTION: STARFLEETOP 0x004aa881
// FUNCTION: STARFLEETOP 0x004aa875
// FUNCTION: STARFLEETOP 0x004aa865
tString g_009186c8 = "Assets/WeaponGroups/wqsb.ini";

// Two tables of 21 points; tState_Tactical's slot 1 (0x004ab0f1) indexes them by the player's race.
// HYPOTHESIS: the points are colours, red, green and blue from 0 to 1; the names are not known.
// MATCH-ONLY: the lists are macros because tools/manifest.py reads a global's definition from one line.
#define POINTS_009185C0 \
{ \
	tPoint3( 0.0f, 0.1f, 0.2f ), \
	tPoint3( 0.2f, 0.0f, 0.0f ), \
	tPoint3( 0.1f, 0.1f, 0.2f ), \
	tPoint3( 0.2f, 0.2f, 0.0f ), \
	tPoint3( 0.0f, 0.0f, 0.2f ), \
	tPoint3( 0.0f, 0.2f, 0.0f ), \
	tPoint3( 0.2025f, 0.0925f, 0.225f ), \
	tPoint3( 0.0175f, 0.215f, 0.2f ), \
	tPoint3( 0.4f, 0.4f, 0.4f ), \
	tPoint3( 0.4f, 0.4f, 0.4f ), \
	tPoint3( 0.4f, 0.4f, 0.4f ), \
	tPoint3( 0.4f, 0.4f, 0.4f ), \
	tPoint3( 0.4f, 0.4f, 0.4f ), \
	tPoint3( 0.4f, 0.4f, 0.4f ), \
	tPoint3( 0.4f, 0.4f, 0.4f ), \
	tPoint3( 0.4f, 0.1f, 0.4f ), \
	tPoint3( 0.2f, 0.2f, 0.2f ), \
	tPoint3( 0.2f, 0.2f, 0.2f ), \
	tPoint3( 0.2f, 0.2f, 0.2f ), \
	tPoint3( 0.2f, 0.2f, 0.2f ), \
	tPoint3( 0.2f, 0.2f, 0.2f ) \
}

// FUNCTION: STARFLEETOP 0x004aa890
tPoint3 g_009185c0[21] = POINTS_009185C0;

#define POINTS_009184C0 \
{ \
	tPoint3( 0.0f, 0.19f, 1.0f ), \
	tPoint3( 0.85f, 0.0f, 0.0f ), \
	tPoint3( 0.0f, 0.56f, 0.31f ), \
	tPoint3( 0.73f, 0.23f, 0.0f ), \
	tPoint3( 0.61f, 0.01f, 0.74f ), \
	tPoint3( 0.0f, 0.5f, 0.0f ), \
	tPoint3( 0.81f, 0.37f, 0.9f ), \
	tPoint3( 0.07f, 0.86f, 0.8f ), \
	tPoint3( 0.7f, 0.7f, 0.7f ), \
	tPoint3( 0.7f, 0.7f, 0.7f ), \
	tPoint3( 0.7f, 0.7f, 0.7f ), \
	tPoint3( 0.7f, 0.7f, 0.7f ), \
	tPoint3( 0.7f, 0.7f, 0.7f ), \
	tPoint3( 0.7f, 0.7f, 0.7f ), \
	tPoint3( 0.7f, 0.7f, 0.7f ), \
	tPoint3( 0.7f, 0.7f, 0.7f ), \
	tPoint3( 0.2f, 0.2f, 0.2f ), \
	tPoint3( 0.2f, 0.2f, 0.2f ), \
	tPoint3( 0.2f, 0.2f, 0.2f ), \
	tPoint3( 0.2f, 0.2f, 0.2f ), \
	tPoint3( 0.2f, 0.2f, 0.2f ) \
}

// FUNCTION: STARFLEETOP 0x004aaa52
tPoint3 g_009184c0[21] = POINTS_009184C0;

// A third table of 21 points, indexed the same way by the same function (0x004ab0f1).
#define POINTS_009183C0 \
{ \
	tPoint3( 0.0f, 1.0f, 0.1f ), \
	tPoint3( 1.0f, 1.0f, 0.6f ), \
	tPoint3( 0.96f, 0.56f, 0.92f ), \
	tPoint3( 0.16f, 0.98f, 0.22f ), \
	tPoint3( 0.67f, 0.02f, 0.81f ), \
	tPoint3( 0.0f, 0.5f, 0.0f ), \
	tPoint3( 0.81f, 0.37f, 0.9f ), \
	tPoint3( 0.07f, 0.86f, 0.8f ), \
	tPoint3( 0.7f, 0.7f, 0.7f ), \
	tPoint3( 0.7f, 0.7f, 0.7f ), \
	tPoint3( 0.7f, 0.7f, 0.7f ), \
	tPoint3( 0.7f, 0.7f, 0.7f ), \
	tPoint3( 0.7f, 0.7f, 0.7f ), \
	tPoint3( 0.7f, 0.7f, 0.7f ), \
	tPoint3( 0.7f, 0.7f, 0.7f ), \
	tPoint3( 0.7f, 0.7f, 0.7f ), \
	tPoint3( 0.2f, 0.2f, 0.2f ), \
	tPoint3( 0.2f, 0.2f, 0.2f ), \
	tPoint3( 0.2f, 0.2f, 0.2f ), \
	tPoint3( 0.2f, 0.2f, 0.2f ), \
	tPoint3( 0.2f, 0.2f, 0.2f ) \
}

// FUNCTION: STARFLEETOP 0x004aac32
tPoint3 g_009183c0[21] = POINTS_009183C0;
