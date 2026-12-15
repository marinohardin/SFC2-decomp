// Unit:      unsorted/fn_004C1000.cpp
// Functions: 0x004c1120 to 0x004c1120, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// HYPOTHESIS: tSoundVolBar has no header yet; this reduced declaration only gives the factory below
// the size 0x124 and the constructor at 0x004c1155.
class tSoundVolBar
{
public:
	tSoundVolBar();

	char	pad00[0x124];
};

// FUNCTION: STARFLEETOP 0x004c1120
tSoundVolBar* fn_004c1120()
{
	return new tSoundVolBar;
}
