// Unit:      unsorted/nAsyncScoreProcedures__tMissionComplete.cpp
// Functions: 0x0059ca20 to 0x0059ca3c, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: only what the deleting destructor needs is declared; RTTI names the class.
namespace nAsyncScoreProcedures { class tMissionComplete
	{
	public:
		virtual ~tMissionComplete();
		// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
		tMissionComplete* scalar_deleting_destructor( unsigned char flags );
	};
}

// FUNCTION: STARFLEETOP 0x0059ca20
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
nAsyncScoreProcedures::tMissionComplete* nAsyncScoreProcedures::tMissionComplete::scalar_deleting_destructor( unsigned char flags )
{
	this->tMissionComplete::~tMissionComplete();
	if( flags & 1 )
		::operator delete( this );
	return this;
}
