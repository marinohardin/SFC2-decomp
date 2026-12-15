// Unit:      unsorted/fn_004C9000.cpp
// Functions: 0x004c91d9 to 0x004c91d9, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// HYPOTHESIS: tFlashPToggle has no header yet; this reduced declaration only gives the factory below
// the size 0x1a0 and the constructor at 0x004c920e.
class tFlashPToggle
{
public:
	tFlashPToggle();

	char	pad00[0x1a0];
};

// FUNCTION: STARFLEETOP 0x004c91d9
tFlashPToggle* fn_004c91d9()
{
	return new tFlashPToggle;
}
