// Unit:      unsorted/fn_00499000.cpp
// Functions: 0x00499146 to 0x00499146, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: slots 1 to 3 are placeholders; only slot 4 (the name) is known from 0x00499146.
// HYPOTHESIS: the base is tTacticalSubState, as for tStandardTacticalSubState; it is declared only
// inside unsorted/tStandardTacticalSubState.cpp, so no base is declared here.
class tHETTacticalSubState
{
public:
	virtual ~tHETTacticalSubState();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual char *vfunction4();
};

// FUNCTION: STARFLEETOP 0x00499146
char *tHETTacticalSubState::vfunction4()
{
	return "HETCommand";
}
