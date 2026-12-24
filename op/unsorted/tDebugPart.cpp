// Unit:      unsorted/tDebugPart.cpp
// Functions: 0x0062a9e0 to 0x0062a9f0, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: only the destructor is declared; the bytes show nothing else of the class.
class tDebugPart
{
public:
	virtual ~tDebugPart();
	void* scalar_deleting_destructor(unsigned char flags);
};

// FUNCTION: STARFLEETOP 0x0062a9f0
void* tDebugPart::scalar_deleting_destructor(unsigned char flags)
{
	// MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
	// harness annotates a function by definition and cannot name the generated one.
	this->tDebugPart::~tDebugPart();
	if (flags & 1)
		::operator delete(this);
	return this;
}
