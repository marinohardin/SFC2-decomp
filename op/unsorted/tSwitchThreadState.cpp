// Unit:      unsorted/tSwitchThreadState.cpp
// Functions: 0x00713590 to 0x007135b0, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>

// HYPOTHESIS: only the destructor and the deleting destructor are declared.
class tSwitchThreadState
{
public:
	virtual ~tSwitchThreadState();
	void* scalar_deleting_destructor(unsigned char flags);
};

// FUNCTION: STARFLEETOP 0x007135b0
void* tSwitchThreadState::scalar_deleting_destructor(unsigned char flags)
{
	// MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
	// harness annotates a function by definition and cannot name the generated one.
	this->tSwitchThreadState::~tSwitchThreadState();
	if (flags & 1)
		::operator delete(this);
	return this;
}
