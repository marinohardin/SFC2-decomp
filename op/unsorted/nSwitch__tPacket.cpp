// Unit:      unsorted/nSwitch__tPacket.cpp
// Functions: 0x007270c0 to 0x00727170, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/DataStore/DataStoreBuffer.h"

namespace nSwitch
{

	using nDataStore::tBuffer;

	// HYPOTHESIS: a tBuffer with no destructor of its own, as the call of tBuffer's shows.
	// The call scores short of exact: ~tBuffer is also known at 0x0053b281, and the table's
	// 0x007270e0 may be this class's own destructor.
	class tPacket : public tBuffer
	{
	public:
		tPacket* scalar_deleting_destructor( unsigned char flags );
	};

};

namespace nSwitch
{

// FUNCTION: STARFLEETOP 0x007270c0
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
tPacket* tPacket::scalar_deleting_destructor( unsigned char flags )
{
	this->tBuffer::~tBuffer();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

};
