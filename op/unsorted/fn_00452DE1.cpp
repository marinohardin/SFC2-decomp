//	fn_00452DE1.cpp: free functions of the marker unit at 0x00452de1; original file unknown.

#include "Tiger/tinifile.h"

// HYPOTHESIS: the NEWDATA1.INI file, opened on first use; the flag records that it was tried
extern char g_0090b511;
extern tINIFile* g_0090b514;

// HYPOTHESIS: the section name used when none is given
extern const char g_0083ad7c[];

// HYPOTHESIS: the callee pops its arguments; __stdcall, or a member that does not read this
// FUNCTION: STARFLEETOP 0x00452ebd
long __stdcall fn_00452ebd(const char* sectionName, const char* key, long def)
{
	if (!g_0090b511)
	{
		g_0090b511 = 1;
		if (!g_0090b514)
			g_0090b514 = tINIFile::mNewINIFile("assets/specs/NEWDATA1.INI", 0);
	}
	if (g_0090b514)
	{
		if (!sectionName)
			sectionName = g_0083ad7c;
		tINISection* section = g_0090b514->mGetSection(sectionName, 0);
		if (section)
			return section->mGetInt32s(key, def);
	}
	return def;
}
