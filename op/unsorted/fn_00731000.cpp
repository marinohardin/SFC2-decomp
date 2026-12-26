// Unit:      unsorted/fn_00731000.cpp
// Functions: 0x007310b0 to 0x00731fe0, 21 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

int __fastcall fn_00732060(char *region);
int __fastcall fn_00732110(char *region);

// HYPOTHESIS: the page type in dx selects the validation callback.
// FUNCTION: STARFLEETOP 0x00731f60
int __fastcall fn_00731f60(char *region, unsigned short type)
{
	int result = 0;
	switch (type)
	{
	case 0:
	case 2:
		return fn_00732060(region);
	case 1:
	case 5:
		return fn_00732110(region);
	case 3:
	case 4:
	case 6:
		result = 1;
	}
	return result;
}
