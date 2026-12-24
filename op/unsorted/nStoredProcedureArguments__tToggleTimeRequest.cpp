// Unit:      unsorted/nStoredProcedureArguments__tToggleTimeRequest.cpp
// Functions: 0x0054f305 to 0x0054f37d, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: declared only as far as its scalar deleting destructor needs.
namespace nStoredProcedureArguments { class tToggleTimeRequest
    {
    public:
        virtual ~tToggleTimeRequest();
        tToggleTimeRequest* scalar_deleting_destructor( unsigned char flags );
    };
}

// FUNCTION: STARFLEETOP 0x0054f319
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and nothing here defines a
// destructor to stack it on, so it is written out as a member.
nStoredProcedureArguments::tToggleTimeRequest* nStoredProcedureArguments::tToggleTimeRequest::scalar_deleting_destructor( unsigned char flags )
{
	this->tToggleTimeRequest::~tToggleTimeRequest();
	if( flags & 1 )
		::operator delete( this );
	return this;
}
