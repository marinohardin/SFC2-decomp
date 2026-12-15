// Unit:      unsorted/fn_004C4727.cpp
// Functions: 0x004c4727 to 0x004c4727, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// HYPOTHESIS: tPowerGauge has no header yet; this reduced declaration only gives the factory below
// the size 0xc8 and the constructor at 0x004c475c.
class tPowerGauge
{
public:
	tPowerGauge();

	char	pad00[0xc8];
};

// FUNCTION: STARFLEETOP 0x004c4727
tPowerGauge* fn_004c4727()
{
	return new tPowerGauge;
}
