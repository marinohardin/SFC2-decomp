// Unit:      unsorted/tNetSessionBase.cpp
// Functions: 0x00432f10 to 0x00432f1e, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the member at +4 and its type; only the destructor's code shows them.
class fn_00432f10_member
{
public:
	~fn_00432f10_member();
};

class tNetSessionBase
{
public:
	virtual ~tNetSessionBase();

	fn_00432f10_member field_04;
};

// FUNCTION: STARFLEETOP 0x00432f1e
// FUNCTION: STARFLEETOP 0x00432f10
tNetSessionBase::~tNetSessionBase()
{
}
