// Unit:      unsorted/tStandardTacticalSubState.cpp
// Functions: 0x004bc9aa to 0x004bca21, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: slots 0 to 3 are placeholders; only slot 4 (the name) is known from 0x004bc9aa.
class tStandardTacticalSubState
{
public:
	virtual ~tStandardTacticalSubState();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual char *vfunction4();
};

// FUNCTION: STARFLEETOP 0x004bc9aa
char *tStandardTacticalSubState::vfunction4()
{
	return "Standard";
}
