// Unit:      unsorted/fn_004C1565.cpp
// Functions: 0x004c1565 to 0x004c178f, 14 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: only the size and the default constructor are known, from fn_004c16ba.
class tDropList
{
public:
	tDropList();

	char	pad00[0x1e8];
};

// FUNCTION: STARFLEETOP 0x004c16ba
tDropList *fn_004c16ba()
{
	return new tDropList;
}
