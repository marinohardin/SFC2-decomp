// Unit:      unsorted/fn_00737479.cpp
// Functions: 0x00737479 to 0x007379ce, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: the fourth argument selects the unsigned conversion.
unsigned long fn_007374ca(const char* text, char** end, int base, int flags);

// FUNCTION: STARFLEETOP 0x007374b3
extern "C" long __cdecl strtol(const char* text, char** end, int base)
{
	return (long)fn_007374ca(text, end, base, 0);
}
