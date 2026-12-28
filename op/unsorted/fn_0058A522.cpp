// Unit:      unsorted/fn_0058A522.cpp
// Functions: 0x0058a522 to 0x0058a76b, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string.h>
#include <string>
#include <sstream>

#include "unsorted/tFighterSpecEntry.h"
#include "unsorted/fn_00402a26_Istream.h"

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

std::ostream& __cdecl fn_00404e8a(std::ostream& os, const std::string& str);
std::istream& __cdecl fn_00404f00(std::istream& _I, std::string& _X);

// The library's extractions as this tree names them: a string (0x00404f00), a long (0x00402a26).
#define READ_STRING(s, x) fn_00404f00((std::istream&)(s), x)
#define READ_LONG(s, x) ((fn_00402a26_Istream&)(s)).fn_00402a26(x)

// Reads the members from one line of text.
// MATCH-ONLY: 0x0058a522 is a member (the original loads ecx with this for the call), but it is
// claimed as a free __stdcall function; the union calls it as a member under that name.
// FUNCTION: STARFLEETOP 0x0058a589
bool tFighterSpecEntry::fn_0058a589(const std::string& text)
{
	std::stringstream stream;
	std::string name;

	fn_00404e8a(stream, text);
	READ_LONG(READ_STRING(READ_STRING(stream, name), field_10), field_20);
	for (int i = 0; i < 5; i++)
		READ_LONG(READ_STRING(READ_STRING(READ_LONG((std::istream&)stream, field_70[i].field_00), field_70[i].field_04),
			field_70[i].field_14), field_70[i].field_24);
	READ_STRING(READ_STRING(READ_LONG(READ_LONG(READ_LONG(READ_LONG(READ_LONG(READ_LONG(READ_LONG(
		READ_LONG(READ_LONG(READ_LONG((std::istream&)stream, field_24), field_28), field_2c), field_30), field_34),
		field_38), field_3c), field_40), field_44), field_48), field_50), field_60);
	union { int (__stdcall *claimed)(const std::string&); int (tFighterSpecEntry::*member)(const std::string&); } index = { ::fn_0058a522 };
	field_0c = (this->*index.member)(name);
	return true;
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
