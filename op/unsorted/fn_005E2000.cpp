// Unit:      unsorted/fn_005E2000.cpp
// Functions: 0x005e20d3 to 0x005e23d0, 16 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

#include "Tiger/tvectormath.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005e1eed
void fn_005e1eed()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global tMatrix at 0x00c38de8; its name is not known.
// FUNCTION: STARFLEETOP 0x005e1efe
tMatrix g_00c38de8;

unsigned int __fastcall fn_006078f5( const unsigned char* p );

// HYPOTHESIS: 29 three-byte entries at 0x007b4fd0 and the values read from them, at 0x00c38e2c;
// their names are not known.
extern const unsigned char g_007b4fd0[29][3];

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no parenthesis.
#define g_00c38e2c_VALUE { \
	fn_006078f5( g_007b4fd0[0] ), \
	fn_006078f5( g_007b4fd0[1] ), \
	fn_006078f5( g_007b4fd0[2] ), \
	fn_006078f5( g_007b4fd0[3] ), \
	fn_006078f5( g_007b4fd0[4] ), \
	fn_006078f5( g_007b4fd0[5] ), \
	fn_006078f5( g_007b4fd0[6] ), \
	fn_006078f5( g_007b4fd0[7] ), \
	fn_006078f5( g_007b4fd0[8] ), \
	fn_006078f5( g_007b4fd0[9] ), \
	fn_006078f5( g_007b4fd0[10] ), \
	fn_006078f5( g_007b4fd0[11] ), \
	fn_006078f5( g_007b4fd0[12] ), \
	fn_006078f5( g_007b4fd0[13] ), \
	fn_006078f5( g_007b4fd0[14] ), \
	fn_006078f5( g_007b4fd0[15] ), \
	fn_006078f5( g_007b4fd0[16] ), \
	fn_006078f5( g_007b4fd0[17] ), \
	fn_006078f5( g_007b4fd0[18] ), \
	fn_006078f5( g_007b4fd0[19] ), \
	fn_006078f5( g_007b4fd0[20] ), \
	fn_006078f5( g_007b4fd0[21] ), \
	fn_006078f5( g_007b4fd0[22] ), \
	fn_006078f5( g_007b4fd0[23] ), \
	fn_006078f5( g_007b4fd0[24] ), \
	fn_006078f5( g_007b4fd0[25] ), \
	fn_006078f5( g_007b4fd0[26] ), \
	fn_006078f5( g_007b4fd0[27] ), \
	fn_006078f5( g_007b4fd0[28] ) }

typedef unsigned int UINT;	// as <windows.h> has it; the manifest reads a one-word type only

// FUNCTION: STARFLEETOP 0x005e1f15
UINT g_00c38e2c[29] = g_00c38e2c_VALUE;

// HYPOTHESIS: a static std::string member at 0x00c38dd8; its class and name are not known.
class g_00c38dd8_Owner
{
public:
	static std::string g_00c38dd8;
};

// FUNCTION: STARFLEETOP 0x005e2112
// FUNCTION: STARFLEETOP 0x005e2106
// FUNCTION: STARFLEETOP 0x005e20d3
std::string g_00c38dd8_Owner::g_00c38dd8 = "MapCompass";

// HYPOTHESIS: a static std::string member at 0x00c38dc0; its class and name are not known.
class g_00c38dc0_Owner
{
public:
	static std::string g_00c38dc0;
};

// FUNCTION: STARFLEETOP 0x005e2178
// FUNCTION: STARFLEETOP 0x005e216c
// FUNCTION: STARFLEETOP 0x005e2139
std::string g_00c38dc0_Owner::g_00c38dc0 = "mapup";

// HYPOTHESIS: a static std::string member at 0x00c38db0; its class and name are not known.
class g_00c38db0_Owner
{
public:
	static std::string g_00c38db0;
};

// FUNCTION: STARFLEETOP 0x005e21de
// FUNCTION: STARFLEETOP 0x005e21d2
// FUNCTION: STARFLEETOP 0x005e219f
std::string g_00c38db0_Owner::g_00c38db0 = "mapdown";

// HYPOTHESIS: a static std::string member at 0x00c38da0; its class and name are not known.
class g_00c38da0_Owner
{
public:
	static std::string g_00c38da0;
};

// FUNCTION: STARFLEETOP 0x005e2244
// FUNCTION: STARFLEETOP 0x005e2238
// FUNCTION: STARFLEETOP 0x005e2205
std::string g_00c38da0_Owner::g_00c38da0 = "mapright";

// HYPOTHESIS: a static std::string member at 0x00c38d90; its class and name are not known.
class g_00c38d90_Owner
{
public:
	static std::string g_00c38d90;
};

// FUNCTION: STARFLEETOP 0x005e22aa
// FUNCTION: STARFLEETOP 0x005e229e
// FUNCTION: STARFLEETOP 0x005e226b
std::string g_00c38d90_Owner::g_00c38d90 = "mapleft";

// HYPOTHESIS: a static std::string member at 0x00c38d80; its class and name are not known.
class g_00c38d80_Owner
{
public:
	static std::string g_00c38d80;
};

// FUNCTION: STARFLEETOP 0x005e2310
// FUNCTION: STARFLEETOP 0x005e2304
// FUNCTION: STARFLEETOP 0x005e22d1
std::string g_00c38d80_Owner::g_00c38d80 = "mapin";

// HYPOTHESIS: a static std::string member at 0x00c38d70; its class and name are not known.
class g_00c38d70_Owner
{
public:
	static std::string g_00c38d70;
};

// FUNCTION: STARFLEETOP 0x005e2376
// FUNCTION: STARFLEETOP 0x005e236a
// FUNCTION: STARFLEETOP 0x005e2337
std::string g_00c38d70_Owner::g_00c38d70 = "mapout";

// HYPOTHESIS: a static std::string member at 0x00c38d60; its class and name are not known.
class g_00c38d60_Owner
{
public:
	static std::string g_00c38d60;
};

// FUNCTION: STARFLEETOP 0x005e23dc
// FUNCTION: STARFLEETOP 0x005e23d0
// FUNCTION: STARFLEETOP 0x005e239d
std::string g_00c38d60_Owner::g_00c38d60 = "mapcenter";

// HYPOTHESIS: a table of seven map control messages, each with the name of its button, at
// 0x00876088; the names of the table and its class are not known. The initializer does not store
// the first message, so 0x11800 is taken from tCompassRose::fn_005e254f, which handles the seven.
struct g_00876088_Entry
{
	long message;
	const char* name;
};

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no parenthesis.
#define g_00876088_VALUE { \
	{ 0x11800, g_00c38dc0_Owner::g_00c38dc0.c_str() }, \
	{ 0x11801, g_00c38db0_Owner::g_00c38db0.c_str() }, \
	{ 0x11802, g_00c38da0_Owner::g_00c38da0.c_str() }, \
	{ 0x11803, g_00c38d90_Owner::g_00c38d90.c_str() }, \
	{ 0x11804, g_00c38d80_Owner::g_00c38d80.c_str() }, \
	{ 0x11805, g_00c38d70_Owner::g_00c38d70.c_str() }, \
	{ 0x11806, g_00c38d60_Owner::g_00c38d60.c_str() } }

// FUNCTION: STARFLEETOP 0x005e23fe
g_00876088_Entry g_00876088[7] = g_00876088_VALUE;
