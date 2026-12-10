// Unit:      unsorted/tAIShieldReinforcementOfficer.cpp
// Functions: 0x0051aa59 to 0x0051adea, 12 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// FUNCTION: STARFLEETOP 0x0051ac5b
long __stdcall fn_0051ac5b(long facing)
{
	switch (facing)
	{
	case 0:
		return 0x01;
	case 1:
		return 0x20;
	case 2:
		return 0x10;
	case 3:
		return 0x08;
	case 4:
		return 0x04;
	case 5:
		return 0x02;
	}
	return 0;
}
