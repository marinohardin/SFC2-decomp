// Unit:      unsorted/fn_005E2501.cpp
// Functions: 0x005e2501 to 0x005e2f60, 50 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)

#include <string>

#include "Tiger/tvectormath.h"
#include "unsorted/tCompassRose.h"

// 0x0079564c is std::string's _Nullstr, so this global is a std::string whose
// pointer sits at 0x00c38ddc.
extern std::string g_00c38dd8;
// HYPOTHESIS: the free cdecl function of seven arguments claimed in unsorted/fn_004D3143.cpp.
class fn_004d3ef7_object;
fn_004d3ef7_object* fn_004d3278( long arg1, long arg2, long arg3, long arg4, long arg5, long arg6, long arg7 );

// FUNCTION: STARFLEETOP 0x005e2501
void tCompassRose::fn_005e2501()
{
	fn_004d3278( (long) g_00c38dd8.c_str(), 0, 0, 0, 0, vfunction1(), vfunction2() );
}

// HYPOTHESIS: a free cdecl function of a name; other units pass it image names. It is claimed
// in unsorted/fn_004D3143.cpp with a long argument, so the pointer is passed as one.
void fn_004d3306( long arg1 );

// FUNCTION: STARFLEETOP 0x005e2539
void tCompassRose::fn_005e2539()
{
	fn_004d3306( (long) g_00c38dd8.c_str() );
}

#include "unsorted/tMetaMapControl.h"

// FUNCTION: STARFLEETOP 0x005e254f
void tCompassRose::fn_005e254f( long *msg )
{
	switch ( *msg )
	{
	case 0x11800:
		field_04->fn_005e4236();
		break;
	case 0x11801:
		field_04->fn_005e425b();
		break;
	case 0x11802:
		field_04->fn_005e4211();
		break;
	case 0x11803:
		field_04->fn_005e41ec();
		break;
	case 0x11804:
		field_04->fn_005e4280();
		break;
	case 0x11805:
		field_04->fn_005e4293();
		break;
	case 0x11806:
		field_04->fn_005e42a6();
		break;
	}
}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005e25ca
void fn_005e25ca()
{
	atexit( fn_004bd431 );
}

unsigned int __fastcall fn_006078f5( const unsigned char* p );

// HYPOTHESIS: 29 three-byte entries at 0x007b5038 and the values read from them, at 0x00c39058;
// their names are not known.
extern unsigned char g_007b5038[][ 3 ];

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no parenthesis.
#define g_00c39058_VALUE { \
	fn_006078f5( g_007b5038[0] ), \
	fn_006078f5( g_007b5038[1] ), \
	fn_006078f5( g_007b5038[2] ), \
	fn_006078f5( g_007b5038[3] ), \
	fn_006078f5( g_007b5038[4] ), \
	fn_006078f5( g_007b5038[5] ), \
	fn_006078f5( g_007b5038[6] ), \
	fn_006078f5( g_007b5038[7] ), \
	fn_006078f5( g_007b5038[8] ), \
	fn_006078f5( g_007b5038[9] ), \
	fn_006078f5( g_007b5038[10] ), \
	fn_006078f5( g_007b5038[11] ), \
	fn_006078f5( g_007b5038[12] ), \
	fn_006078f5( g_007b5038[13] ), \
	fn_006078f5( g_007b5038[14] ), \
	fn_006078f5( g_007b5038[15] ), \
	fn_006078f5( g_007b5038[16] ), \
	fn_006078f5( g_007b5038[17] ), \
	fn_006078f5( g_007b5038[18] ), \
	fn_006078f5( g_007b5038[19] ), \
	fn_006078f5( g_007b5038[20] ), \
	fn_006078f5( g_007b5038[21] ), \
	fn_006078f5( g_007b5038[22] ), \
	fn_006078f5( g_007b5038[23] ), \
	fn_006078f5( g_007b5038[24] ), \
	fn_006078f5( g_007b5038[25] ), \
	fn_006078f5( g_007b5038[26] ), \
	fn_006078f5( g_007b5038[27] ), \
	fn_006078f5( g_007b5038[28] ) }

typedef unsigned long ULONG;	// as <windows.h> has it; the manifest reads a one-word type only

// FUNCTION: STARFLEETOP 0x005e25db
ULONG g_00c39058[29] = g_00c39058_VALUE;

// FUNCTION: STARFLEETOP 0x005e27d8
// FUNCTION: STARFLEETOP 0x005e27cc
// FUNCTION: STARFLEETOP 0x005e2799
std::string g_00c39048 = "MetaBigShip";

// FUNCTION: STARFLEETOP 0x005e282e
// FUNCTION: STARFLEETOP 0x005e2822
// FUNCTION: STARFLEETOP 0x005e27ef
std::string g_00c39038 = "MetaMediumPlanet";

// FUNCTION: STARFLEETOP 0x005e2884
// FUNCTION: STARFLEETOP 0x005e2878
// FUNCTION: STARFLEETOP 0x005e2845
std::string g_00c39028 = "MetaMediumSB1Icon";

// FUNCTION: STARFLEETOP 0x005e28da
// FUNCTION: STARFLEETOP 0x005e28ce
// FUNCTION: STARFLEETOP 0x005e289b
std::string g_00c39018 = "MetaMediumPlayerIcon";

// FUNCTION: STARFLEETOP 0x005e2930
// FUNCTION: STARFLEETOP 0x005e2924
// FUNCTION: STARFLEETOP 0x005e28f1
std::string g_00c39008 = "DefenseIcon";

// FUNCTION: STARFLEETOP 0x005e2986
// FUNCTION: STARFLEETOP 0x005e297a
// FUNCTION: STARFLEETOP 0x005e2947
std::string g_00c38ff8 = "EconomyIcon";

// FUNCTION: STARFLEETOP 0x005e29dc
// FUNCTION: STARFLEETOP 0x005e29d0
// FUNCTION: STARFLEETOP 0x005e299d
std::string g_00c38fe8 = "ImpedenceIcon";

// FUNCTION: STARFLEETOP 0x005e2a32
// FUNCTION: STARFLEETOP 0x005e2a26
// FUNCTION: STARFLEETOP 0x005e29f3
std::string g_00c38fd8 = "CurrentHexIn";

// FUNCTION: STARFLEETOP 0x005e2a88
// FUNCTION: STARFLEETOP 0x005e2a7c
// FUNCTION: STARFLEETOP 0x005e2a49
std::string g_00c38fc8 = "CurrentHexMed";

// FUNCTION: STARFLEETOP 0x005e2ade
// FUNCTION: STARFLEETOP 0x005e2ad2
// FUNCTION: STARFLEETOP 0x005e2a9f
std::string g_00c38fb8 = "MetaMediumPlayerIcon";

// FUNCTION: STARFLEETOP 0x005e2b34
// FUNCTION: STARFLEETOP 0x005e2b28
// FUNCTION: STARFLEETOP 0x005e2af5
std::string g_00c38fa8 = "space1";

// FUNCTION: STARFLEETOP 0x005e2b8a
// FUNCTION: STARFLEETOP 0x005e2b7e
// FUNCTION: STARFLEETOP 0x005e2b4b
std::string g_00c38f98 = "nebula1";

// FUNCTION: STARFLEETOP 0x005e2be0
// FUNCTION: STARFLEETOP 0x005e2bd4
// FUNCTION: STARFLEETOP 0x005e2ba1
std::string g_00c38f88 = "asteroids1";

// FUNCTION: STARFLEETOP 0x005e2c36
// FUNCTION: STARFLEETOP 0x005e2c2a
// FUNCTION: STARFLEETOP 0x005e2bf7
std::string g_00c38f78 = "blackhole1";

// FUNCTION: STARFLEETOP 0x005e2c8c
// FUNCTION: STARFLEETOP 0x005e2c80
// FUNCTION: STARFLEETOP 0x005e2c4d
std::string g_00c38f68 = "GreyScaleHex";

// FUNCTION: STARFLEETOP 0x005e2ce2
// FUNCTION: STARFLEETOP 0x005e2cd6
// FUNCTION: STARFLEETOP 0x005e2ca3
std::string g_00c38f58 = "space1L";

// FUNCTION: STARFLEETOP 0x005e2d38
// FUNCTION: STARFLEETOP 0x005e2d2c
// FUNCTION: STARFLEETOP 0x005e2cf9
std::string g_00c38f48 = "nebula1L";

// FUNCTION: STARFLEETOP 0x005e2d8e
// FUNCTION: STARFLEETOP 0x005e2d82
// FUNCTION: STARFLEETOP 0x005e2d4f
std::string g_00c38f38 = "asteroids1L";

// FUNCTION: STARFLEETOP 0x005e2de4
// FUNCTION: STARFLEETOP 0x005e2dd8
// FUNCTION: STARFLEETOP 0x005e2da5
std::string g_00c38f28 = "blackhole1L";

// FUNCTION: STARFLEETOP 0x005e2e3a
// FUNCTION: STARFLEETOP 0x005e2e2e
// FUNCTION: STARFLEETOP 0x005e2dfb
std::string g_00c38f18 = "GreyScaleHexL";

// FUNCTION: STARFLEETOP 0x005e2e90
// FUNCTION: STARFLEETOP 0x005e2e84
// FUNCTION: STARFLEETOP 0x005e2e51
std::string g_00c38f08 = "GreyTinyHex";

// FUNCTION: STARFLEETOP 0x005e2ee6
// FUNCTION: STARFLEETOP 0x005e2eda
// FUNCTION: STARFLEETOP 0x005e2ea7
std::string g_00c38ef8 = "GreyTinyHexP";

// FUNCTION: STARFLEETOP 0x005e2f3c
// FUNCTION: STARFLEETOP 0x005e2f30
// FUNCTION: STARFLEETOP 0x005e2efd
std::string g_00c38ee8 = "GreyTinyHexSB";

// HYPOTHESIS: a global tMatrix at 0x00c38ea0; its name is not known.
// FUNCTION: STARFLEETOP 0x005e2f4e
tMatrix g_00c38ea0;

#include "unsorted/tMetaMapControl.h"

// FUNCTION: STARFLEETOP 0x005e2f60
tMetaMapControl *fn_005e2f60()
{
	return new tMetaMapControl;
}
