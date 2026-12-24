// Unit:      unsorted/nSwitch__tCentralObjectDirectory.cpp
// Functions: 0x00722850 to 0x00722920, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Switch/ObjectDirectory.h"

namespace nSwitch
{

	// HYPOTHESIS: only the members the deleting destructor needs.
	class tCentralObjectDirectory : public tObjectDirectory
	{
	public:
		virtual ~tCentralObjectDirectory();
		tCentralObjectDirectory* scalar_deleting_destructor( unsigned char flags );
	};

};

namespace nSwitch
{

// FUNCTION: STARFLEETOP 0x00722900
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
tCentralObjectDirectory* tCentralObjectDirectory::scalar_deleting_destructor( unsigned char flags )
{
	this->tCentralObjectDirectory::~tCentralObjectDirectory();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

};
