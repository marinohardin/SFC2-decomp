// Unit:      unsorted/tHelpSettings.cpp
// Functions: 0x00604831 to 0x006048a2, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: only the destructor is declared; the rest of the class is not recovered.
class tHelpSettings
{
public:
	virtual ~tHelpSettings();
	// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
	tHelpSettings* scalar_deleting_destructor( unsigned char flags );
};

// FUNCTION: STARFLEETOP 0x00604886
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
tHelpSettings* tHelpSettings::scalar_deleting_destructor( unsigned char flags )
{
	this->tHelpSettings::~tHelpSettings();
	if( flags & 1 )
		::operator delete( this );
	return this;
}
