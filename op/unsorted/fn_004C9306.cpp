// Unit:      unsorted/fn_004C9306.cpp
// Functions: 0x004c9306 to 0x004c9306, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// HYPOTHESIS: tDisableToggle has no header yet; this reduced declaration only gives the factory below
// the size 0x1ec and the constructor at 0x004c933b.
class tDisableToggle
{
public:
	tDisableToggle();

	char	pad00[0x1ec];
};

// FUNCTION: STARFLEETOP 0x004c9306
tDisableToggle* fn_004c9306()
{
	return new tDisableToggle;
}
