// Unit:      unsorted/nDataStore__tBuffer.cpp
// Functions: 0x0053b216 to 0x0053b281, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// MATCH-ONLY: the buffer's vector is the folded one whose destructor the original calls.
#define DATASTORE_FOLDED_BUFFER_VECTOR
// MATCH-ONLY: the header's inline users of the byte vector do not compile against that type.
#define DATASTORE_OUT_OF_LINE_WRITE
#define DATASTORE_OUT_OF_LINE_BUFFER_GET
#define DATASTORE_OUT_OF_LINE_BUFFER_READ
#include "unsorted/fn_005717f7_vector.h"
#include "Common/DataStore/DataStoreBuffer.h"

namespace nDataStore
{

// FUNCTION: STARFLEETOP 0x0053b216
inline tBuffer::tBuffer( iBufferSize initSize )
{
	// MATCH-ONLY: fBuffer is declared as the folded vector here; the call is the byte vector's.
	((std::vector< byte >*)&fBuffer)->reserve( initSize );
}

// The deleting destructor (0x0053b265) is emitted with the vftable.
// FUNCTION: STARFLEETOP 0x0053b265
// FUNCTION: STARFLEETOP 0x0053b281
inline tBuffer::~tBuffer()
{
}

}

// MATCH-ONLY: never called; with inlining off it makes VC6 emit the destructor above out of line.
#pragma inline_depth(0)
void fn_0053b281_use( nDataStore::tBuffer* buffer )
{
	buffer->tBuffer::~tBuffer();
}

// MATCH-ONLY: never called; makes VC6 emit the constructor above out of line.
void fn_0053b216_use( unsigned long size )
{
	nDataStore::tBuffer buffer( size );
}
#pragma inline_depth()
