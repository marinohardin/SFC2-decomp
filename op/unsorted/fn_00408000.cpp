// Unit:      unsorted/fn_00408000.cpp
// Functions: 0x004082c3 to 0x00408867, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

int fn_0040f9ea(char *a, char *b);

// The index of name in names, or defaultIndex when it is not there.
// FUNCTION: STARFLEETOP 0x00408320
int __stdcall fn_00408320(char *name, char **names, int count, int defaultIndex)
{
	if (name && names && *name)
	{
		for (int i = 0; i < count; i++)
		{
			if (fn_0040f9ea(name, names[i]) == 0)
				return i;
		}
	}
	return defaultIndex;
}
