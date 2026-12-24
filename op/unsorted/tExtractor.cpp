// Unit:      unsorted/tExtractor.cpp
// Functions: 0x0070e6b0 to 0x0070e6e0, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: only the destructor is declared; the bytes show nothing else of the class.
class tExtractor
{
public:
	virtual ~tExtractor();
	void* scalar_deleting_destructor(unsigned char flags);
};

// FUNCTION: STARFLEETOP 0x0070e6c0
void* tExtractor::scalar_deleting_destructor(unsigned char flags)
{
	// MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
	// harness annotates a function by definition and cannot name the generated one.
	this->tExtractor::~tExtractor();
	if (flags & 1)
		::operator delete(this);
	return this;
}
