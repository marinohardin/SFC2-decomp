// Unit:      unsorted/fn_004C9EC0.cpp
// Functions: 0x004c9ec0 to 0x004c9ec0, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// HYPOTHESIS: tFlashButton has no header yet; this reduced declaration only gives the factory below
// the size 0x198 and the constructor at 0x004c9ef5.
class tFlashButton
{
public:
	tFlashButton();

	char	pad00[0x198];
};

// FUNCTION: STARFLEETOP 0x004c9ec0
tFlashButton* fn_004c9ec0()
{
	return new tFlashButton;
}
