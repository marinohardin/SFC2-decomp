// Unit:      unsorted/nSwitch__tSwitch.cpp
// Functions: 0x007136f0 to 0x00713a20, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>

namespace nSwitch
{

	// HYPOTHESIS: only the destructor and the deleting destructor are declared.
	class tSwitch
	{
	public:
		virtual ~tSwitch();
		void* scalar_deleting_destructor(unsigned char flags);
	};

};

// FUNCTION: STARFLEETOP 0x00713850
void* nSwitch::tSwitch::scalar_deleting_destructor(unsigned char flags)
{
	// MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
	// harness annotates a function by definition and cannot name the generated one.
	this->tSwitch::~tSwitch();
	if (flags & 1)
		::operator delete(this);
	return this;
}
