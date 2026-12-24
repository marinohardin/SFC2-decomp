// Unit:      unsorted/nSwitch__tPong.cpp
// Functions: 0x00714aa0 to 0x00714ac0, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>

namespace nSwitch
{

	// HYPOTHESIS: only what the deleting destructor needs is declared; 0x00714a90 is the thunk it
	// calls to destroy the object.
	class tPong
	{
	public:
		void fn_00714a90();
		void* scalar_deleting_destructor(unsigned char flags);
	};

};

// FUNCTION: STARFLEETOP 0x00714aa0
void* nSwitch::tPong::scalar_deleting_destructor(unsigned char flags)
{
	// MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
	// harness annotates a function by definition and cannot name the generated one.
	fn_00714a90();
	if (flags & 1)
		::operator delete(this);
	return this;
}
