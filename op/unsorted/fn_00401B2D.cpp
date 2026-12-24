// Unit:      unsorted/fn_00401B2D.cpp
// Functions: 0x00401b2d to 0x00401c57, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

int fn_0040f9ea(char *a, char *b);
int __stdcall fn_00401c57(char *name, char **names, int count, int defaultIndex);

extern char* g_0083e2ec[];
extern char* g_00842038[];
extern char* g_00841ddc[];

// FUNCTION: STARFLEETOP 0x00401bf1
int __stdcall fn_00401bf1(const std::string &name)
{
	return fn_00401c57((char *)name.c_str(), g_0083e2ec, 26, 0);
}

// FUNCTION: STARFLEETOP 0x00401c13
int __stdcall fn_00401c13(const std::string &name)
{
	return fn_00401c57((char *)name.c_str(), g_00842038, 48, -1);
}

// FUNCTION: STARFLEETOP 0x00401c35
int __stdcall fn_00401c35(const std::string &name)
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
