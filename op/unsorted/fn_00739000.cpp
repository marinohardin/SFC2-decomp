// Unit:      unsorted/fn_00739000.cpp
// Functions: 0x0073908a to 0x00739f4d, 40 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <string.h>

// HYPOTHESIS: 0x00738dcf accepts a network share root with one optional trailing separator.
// FUNCTION: STARFLEETOP 0x0073908a
int fn_0073908a(const char* path)
{
	if (strlen(path) < 5 || (path[0] != '\\' && path[0] != '/') ||
		(path[1] != '\\' && path[1] != '/'))
		return 0;
	const char* p = path + 3;
	while (*p && *p != '\\' && *p != '/')
		++p;
	if (!*p || !p[1])
		return 0;
	++p;
	while (*p && *p != '\\' && *p != '/')
		++p;
	if (*p && p[1])
		return 0;
	return 1;
}
