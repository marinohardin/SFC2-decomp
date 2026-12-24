// Unit:      unsorted/nSwitch__tPublishUniqueName.cpp
// Functions: 0x007230b0 to 0x007232d0, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

namespace nSwitch
{

	// HYPOTHESIS: only the members the deleting destructor needs.
	class tPublishUniqueName
	{
	public:
		virtual ~tPublishUniqueName();
		tPublishUniqueName* scalar_deleting_destructor( unsigned char flags );
	};

};

namespace nSwitch
{

// FUNCTION: STARFLEETOP 0x007232d0
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
tPublishUniqueName* tPublishUniqueName::scalar_deleting_destructor( unsigned char flags )
{
	this->tPublishUniqueName::~tPublishUniqueName();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

};
