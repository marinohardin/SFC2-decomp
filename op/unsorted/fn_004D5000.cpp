// Unit:      unsorted/fn_004D5000.cpp
// Functions: 0x004d5913 to 0x004d5913, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// HYPOTHESIS: tWeaponButton has no header yet; this reduced declaration only gives the factory below
// the size 0x208 and the constructor at 0x004d5948.
class tWeaponButton
{
public:
	tWeaponButton();

	char	pad00[0x208];
};

// FUNCTION: STARFLEETOP 0x004d5913
tWeaponButton* fn_004d5913()
{
	return new tWeaponButton;
}
