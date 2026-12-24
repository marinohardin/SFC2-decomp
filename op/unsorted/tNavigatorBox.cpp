// Unit:      unsorted/tNavigatorBox.cpp
// Functions: 0x006875a0 to 0x006875d0, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: only the members the deleting destructor needs; the class is declared nowhere else.
class tNavigatorBox
{
public:
	virtual ~tNavigatorBox();
	tNavigatorBox *scalar_deleting_destructor( unsigned char flags );
};

// MATCH-ONLY: spells out the compiler-generated deleting destructor, so that the destructor
// is not defined here.
// FUNCTION: STARFLEETOP 0x006875b0
tNavigatorBox *tNavigatorBox::scalar_deleting_destructor( unsigned char flags )
{
	this->tNavigatorBox::~tNavigatorBox();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}
