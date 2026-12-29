// Unit:      unsorted/tFighterSpec_00401B2D.cpp
// Functions: 0x00401b2d to 0x00401c57, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFighterSpec.h"

int fn_0040f9ea(char *a, char *b);
int __stdcall fn_00401c57(char *name, char **names, int count, int defaultIndex);

extern char* g_0083e2ec[];
extern char* g_00842038[];
extern char* g_00841ddc[];

// FUNCTION: STARFLEETOP 0x00401b2d
tFighterSpec& tFighterSpec::operator=(const tFighterSpec& other)
{
    m04 = other.m04;
    m08 = other.m08;
    m18 = other.m18;
    m1c = other.m1c;
    m20 = other.m20;
    m24 = other.m24;
    m28 = other.m28;
    m2c = other.m2c;
    m30 = other.m30;
    m34 = other.m34;
    m38 = other.m38;
    m3c = other.m3c;
    m40 = other.m40;
    m44 = other.m44;
    m48 = other.m48;
    m58 = other.m58;
    for (int i = 0; i < 5; i++)
    {
        m68[i].m00 = other.m68[i].m00;
        m68[i].m0c = other.m68[i].m0c;
        m68[i].m08 = other.m68[i].m08;
        m68[i].m04 = other.m68[i].m04;
    }
    return *this;
}

// FUNCTION: STARFLEETOP 0x00401bf1
int tFighterSpec::fn_00401bf1(const std::string &name)
{
	return fn_00401c57((char *)name.c_str(), g_0083e2ec, 26, 0);
}

// FUNCTION: STARFLEETOP 0x00401c13
int tFighterSpec::fn_00401c13(const std::string &name)
{
	return fn_00401c57((char *)name.c_str(), g_00842038, 48, -1);
}

// FUNCTION: STARFLEETOP 0x00401c35
int tFighterSpec::fn_00401c35(const std::string &name)
{
	return fn_00401c57((char *)name.c_str(), g_00841ddc, 54, 0);
}

// The index of name in names, or defaultIndex when it is not there.
// FUNCTION: STARFLEETOP 0x00401c57
int __stdcall fn_00401c57(char *name, char **names, int count, int defaultIndex)
{
	if (name && names && *name)
	{
		for (int i = 0; i < count; i++)
		{
			if (fn_0040f9ea(name, names[i]) == 0)
				return i;
		}
	}
	return defaultIndex;
}
