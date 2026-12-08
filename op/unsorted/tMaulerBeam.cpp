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
