// Unit:      unsorted/fn_004C1338.cpp
// Functions: 0x004c1338 to 0x004c1338, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// HYPOTHESIS: tVoiceVolBar has no header yet; this reduced declaration only gives the factory below
// the size 0x124 and the constructor at 0x004c136d.
class tVoiceVolBar
{
public:
	tVoiceVolBar();

	char	pad00[0x124];
};

// FUNCTION: STARFLEETOP 0x004c1338
tVoiceVolBar* fn_004c1338()
{
	return new tVoiceVolBar;
}
