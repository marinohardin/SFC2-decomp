// Unit:      unsorted/fn_00734000.cpp
// Functions: 0x00734150 to 0x00734fa0, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: the allocation size includes a 16-byte header. The pointer arrives in ecx.
// FUNCTION: STARFLEETOP 0x00734810
unsigned long __fastcall fn_00734810(void *memory)
{
	return ((unsigned long *)memory)[-2] - 16;
}
