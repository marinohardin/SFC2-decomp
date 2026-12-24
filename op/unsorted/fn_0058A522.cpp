// Unit:      unsorted/fn_0058A522.cpp
// Functions: 0x0058a522 to 0x0058a76b, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string.h>
#include <string>

extern "C" int atexit(void (*func)(void));

int __stdcall fn_0058a544(char *name, char **names, int count, int defaultIndex);

extern char* g_0083e2ec[];

// FUNCTION: STARFLEETOP 0x0058a522
int __stdcall fn_0058a522(const std::string &name)
{
	return fn_0058a544((char *)name.c_str(), g_0083e2ec, 26, 0);
}

// The index of name in names, or defaultIndex when it is not there.
// FUNCTION: STARFLEETOP 0x0058a544
int __stdcall fn_0058a544(char *name, char **names, int count, int defaultIndex)
{
	if (name && names && *name)
	{
		for (int i = 0; i < count; i++)
		{
			if (stricmp(name, names[i]) == 0)
				return i;
		}
	}
	return defaultIndex;
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0058a753
void fn_0058a753()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0058a75f
void fn_0058a75f()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0058a76b
void fn_0058a76b()
{
	atexit(fn_004bd431);
}
