// Unit:      unsorted/fn_005FC000.cpp
// Functions: 0x005fc015 to 0x005fc069, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// 0x005fc048, 0x005fc069 and 0x005fc075 belong to a definition in unsorted/fn_005FB000.cpp: their
// guard bit continues the ones of that unit.

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x005fc021 is not defined in a unit yet.
void fn_005fc021();

// FUNCTION: STARFLEETOP 0x005fc015
void fn_005fc015()
{
	atexit(fn_005fc021);
}
