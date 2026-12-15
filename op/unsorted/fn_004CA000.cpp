// Unit:      unsorted/fn_004CA000.cpp
// Functions: 0x004ca03e to 0x004ca03e, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// HYPOTHESIS: tFlashVarButton has no header yet; this reduced declaration only gives the factory below
// the size 0x1b8 and the constructor at 0x004ca073.
class tFlashVarButton
{
public:
	tFlashVarButton();

	char	pad00[0x1b8];
};

// FUNCTION: STARFLEETOP 0x004ca03e
tFlashVarButton* fn_004ca03e()
{
	return new tFlashVarButton;
}
