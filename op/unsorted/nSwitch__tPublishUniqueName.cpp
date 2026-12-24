// Unit:      unsorted/nSwitch__tPublishUniqueName.cpp
// Functions: 0x007230b0 to 0x007232d0, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/DataStore/Streamable.h"
#include "unsorted/nSwitch__tUniqueName.h"
#include "unsorted/nSwitch__tAddress.h"

namespace nSwitch
{

	// Name from the exe's RTTI (.?AVtPublishUniqueName@nSwitch@@), vftable 0x007bb974. The base and
	// the members are the ones the destructor 0x00723270 destroys.
	class tPublishUniqueName : public nDataStore::tStreamable
	{
	public:
		tPublishUniqueName* scalar_deleting_destructor( unsigned char flags );
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );

	protected:
		tUniqueName field_0c;
		tAddress field_3c;
	};

};

namespace nSwitch
{

// The destructor is implicit: it stores no vtable pointer, so the class declares none.
// FUNCTION: STARFLEETOP 0x00723270 ??1tPublishUniqueName@nSwitch@@UAE@XZ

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
