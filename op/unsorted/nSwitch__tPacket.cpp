// Unit:      unsorted/nSwitch__tPacket.cpp
// Functions: 0x007270c0 to 0x00727170, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <vector>
#include "Common/BaseTypes.h"

#include "unsorted/fn_00727170_assign.h"




































#include "unsorted/nSwitch__tPacket.h"

// The SDK's inline constructor and destructor, expanded into the packet's below as in the original.
inline nDataStore::tBuffer::tBuffer( iBufferSize initSize )
{
	fBuffer.reserve( initSize );
}

inline nDataStore::tBuffer::~tBuffer()
{
}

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

// FUNCTION: STARFLEETOP 0x00727170
nSwitch::tPacket::tPacket( const tAddress& address, int32 param_2, const nDataStore::tBuffer* buffer )
	: field_8( address ), field_50( param_2 ), field_6c( false )
{
	if( buffer != NULL )
	{
		field_6c = true;
		field_54 = *buffer;
	}
}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x00727350
void fn_00727350()
{
	atexit( fn_004bd431 );
}
