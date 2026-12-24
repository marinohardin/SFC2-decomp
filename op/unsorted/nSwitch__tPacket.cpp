// Unit:      unsorted/nSwitch__tPacket.cpp
// Functions: 0x007270c0 to 0x00727170, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/DataStore/DataStoreBuffer.h"
#include "Common/SmartPtr.h"
#include "unsorted/nSwitch__tAddress.h"

// The SDK's inline destructor, expanded into the packet's below as in the original.
inline nDataStore::tBuffer::~tBuffer()
{
}

// HYPOTHESIS: the base and the two members with destructors are the ones 0x007270e0 destroys, at
// +0, +8 and +0x54; what lies between them is not known. The class declares no destructor: the
// original's stores no vftable of its own.
namespace nSwitch { class tPacket : public tRefCount
{
public:
	tPacket* scalar_deleting_destructor( unsigned char flags );

protected:
	tAddress field_8;
	int32 field_50;
	nDataStore::tBuffer field_54;
}; }

// FUNCTION: STARFLEETOP 0x007270c0
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
nSwitch::tPacket* nSwitch::tPacket::scalar_deleting_destructor( unsigned char flags )
{
	this->tPacket::~tPacket();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// The compiler generates this destructor; the symbol table names it for the buffer it expands.
// FUNCTION: STARFLEETOP 0x007270e0 ??1tPacket@nSwitch@@UAE@XZ
