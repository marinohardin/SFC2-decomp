// Unit:      unsorted/fn_004C0F6E.cpp
// Functions: 0x004c0f6e to 0x004c0f6e, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// HYPOTHESIS: tChargeRateBar has no header yet; this reduced declaration only gives the factory below
// the size 0x164 and the constructor at 0x004c0fa3.
class tChargeRateBar
{
public:
	tChargeRateBar();

	char	pad00[0x164];
};

// FUNCTION: STARFLEETOP 0x004c0f6e
tChargeRateBar* fn_004c0f6e()
{
	return new tChargeRateBar;
}
