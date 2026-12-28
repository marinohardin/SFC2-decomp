// Unit:      unsorted/fn_00737CBE.cpp
// Functions: 0x00737cbe to 0x00737fad, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: the vftable prefix points to the complete object locator.
// Its displacement fields are read at +4 and +8 by the dynamic cast path.
// FUNCTION: STARFLEETOP 0x00737cbe
char* fn_00737cbe(char* object)
{
	const int* locator = (*(const int***)object)[-1];
	char* base = object - locator[1];
	if (locator[2])
		base += *(int*)(object - locator[2]);
	return base;
}
