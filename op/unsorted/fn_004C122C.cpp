// Unit:      unsorted/fn_004C122C.cpp
// Functions: 0x004c122c to 0x004c122c, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// HYPOTHESIS: tMusicVolBar has no header yet; this reduced declaration only gives the factory below
// the size 0x124 and the constructor at 0x004c1261.
class tMusicVolBar
{
public:
	tMusicVolBar();

	char	pad00[0x124];
};

// FUNCTION: STARFLEETOP 0x004c122c
tMusicVolBar* fn_004c122c()
{
	return new tMusicVolBar;
}
