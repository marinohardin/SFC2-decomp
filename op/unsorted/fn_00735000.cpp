// Unit:      unsorted/fn_00735000.cpp
// Functions: 0x00735170 to 0x00735c10, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: the count at +0xd8 indexes pairs of words starting at +0x10.
// FUNCTION: STARFLEETOP 0x00735bf0
void __fastcall fn_00735bf0(char *stack, unsigned long *result)
{
	int index = --*(int *)(stack + 0xd8);
	result[0] = *(unsigned long *)(stack + index * 8 + 0x10);
	result[1] = *(unsigned long *)(stack + index * 8 + 0x14);
}
