#include "unsorted/tMaulerBeam.h"
#include "unsorted/fn_0040ce21_type.h"

extern const float g_007a7d2c;
extern const float g_007a7d30;

// FUNCTION: STARFLEETOP 0x004e1652
unsigned tMaulerBeam::mStreamOutSystemSpecificData(tSFCStream &s, unsigned aFlags, unsigned mode)
{
	static fn_0040ce21_type marker("tMaulerBeam::mStreamOutSystemSpecificData");

	return tBaseWeapon::mStreamOutSystemSpecificData(s, aFlags, mode);
}

// HYPOTHESIS: table consumed by the object at offset 0x148.
extern unsigned char g_0092eeb4[];

// FUNCTION: STARFLEETOP 0x004e16bb
void tMaulerBeam::vfunction148()
{
	field_148.fn_0050bfaa();
	field_148.fn_004d6fd4();
	field_148.fn_004d6f22(g_0092eeb4, 3);
}

// FUNCTION: STARFLEETOP 0x004e173e
void tMaulerBeam::vfunction65(char)
{
	field_38 = 1.0f;
	field_d4 = g_007a7d2c;
}

// FUNCTION: STARFLEETOP 0x004e1751
float tMaulerBeam::vfunction143(char, unsigned char)
{
	return g_007a7d2c;
}

// FUNCTION: STARFLEETOP 0x004e175a
float tMaulerBeam::vfunction142(char, unsigned char)
{
	return g_007a7d30;
}

// FUNCTION: STARFLEETOP 0x004e1816
float tMaulerBeam::vfunction135(unsigned char)
{
	return field_470;
}
