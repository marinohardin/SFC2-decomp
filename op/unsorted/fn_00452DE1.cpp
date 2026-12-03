//	fn_00452DE1.cpp: free functions of the marker unit at 0x00452de1; original file unknown.

#include "Tiger/tinifile.h"

class tSFCStream;

void fn_0040ecfd(char* text, tSFCStream& buf, unsigned char flags);
void fn_0040e689(tSFCStream& buf);
void fn_0040e9df(long* value, tSFCStream& buf, unsigned char flags, char* name);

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

// HYPOTHESIS: the second argument is not read; its type and meaning are unknown
// FUNCTION: STARFLEETOP 0x00452f97
long fn_00452f97(tSFCStream& buf, long param_2, unsigned char flags)
{
	char title[256];
	fn_0040ecfd(title, buf, flags);
	fn_0040e689(buf);
	long id;
	fn_0040e9df(&id, buf, flags, "fUniqueShipSystemID");
	fn_0040e689(buf);
	return id;
}
