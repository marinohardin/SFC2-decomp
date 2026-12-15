// Unit:      unsorted/fn_004C1444.cpp
// Functions: 0x004c1444 to 0x004c1444, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// HYPOTHESIS: tScrollSpeedBar has no header yet; this reduced declaration only gives the factory below
// the size 0x124 and the constructor at 0x004c1479.
class tScrollSpeedBar
{
public:
	tScrollSpeedBar();

	char	pad00[0x124];
};

// FUNCTION: STARFLEETOP 0x004c1444
tScrollSpeedBar* fn_004c1444()
{
	return new tScrollSpeedBar;
}
