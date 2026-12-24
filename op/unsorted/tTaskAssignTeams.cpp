// Unit:      unsorted/tTaskAssignTeams.cpp
// Functions: 0x0057ea11 to 0x0057ea54, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: only the virtual destructor is known; the base and the members are not recovered.
class tTaskAssignTeams
{
public:
	virtual ~tTaskAssignTeams();
};

// FUNCTION: STARFLEETOP 0x0057ea38
// FUNCTION: STARFLEETOP 0x0057ea54
tTaskAssignTeams::~tTaskAssignTeams()
{
}
