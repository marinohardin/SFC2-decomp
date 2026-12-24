// Unit:      unsorted/fn_005E19F2.cpp
// Functions: 0x005e19f2 to 0x005e1b24, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: what the two numberings are is not known.
// FUNCTION: STARFLEETOP 0x005e1b24
int __stdcall fn_005e1b24( int param_1 )
{
	switch( param_1 )
	{
	case 0:
	case 2:
		return 6;
	case 3:
	case 5:
		return 7;
	case 4:
	case 6:
	case 8:
		return 8;
	case 7:
	case 9:
		return 9;
	case 10:
		return 10;
	case 11:
	case 12:
		return 11;
	case 14:
		return 12;
	case 15:
		return 13;
	case 16:
	case 17:
		return 14;
	default:
		return 14;
	}
}
