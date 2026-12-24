// Unit:      unsorted/tScrollNotifier.cpp
// Functions: 0x00687330 to 0x006873a0, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: only the members the deleting destructor needs; the class is declared nowhere else.
class tScrollNotifier
{
public:
	virtual ~tScrollNotifier();
	tScrollNotifier *scalar_deleting_destructor( unsigned char flags );
};

// MATCH-ONLY: spells out the compiler-generated deleting destructor, so that the destructor
// is not defined here.
// FUNCTION: STARFLEETOP 0x006873a0
tScrollNotifier *tScrollNotifier::scalar_deleting_destructor( unsigned char flags )
{
	this->tScrollNotifier::~tScrollNotifier();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}
