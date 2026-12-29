// Unit:      unsorted/nDataStore__tBuffer_00428313.cpp
// Functions: 0x00428313 to 0x00428313, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#define DATASTORE_OUT_OF_LINE_BUFFER_READ
#include "Common/DataStore/DataStoreBuffer.h"

namespace nDataStore {

// MATCH-ONLY: the original compiled this inline body from DataStoreBuffer.cpp, which its header
// includes; the exe's exception carries that file (0x0083e1c0) and line 129. They are written as
// the constants the exe holds, so the unit needs no #line.
// FUNCTION: STARFLEETOP 0x00428313
void tBuffer::Read( byte* data, int32 size, iPos getPos ) const
{
	if( getPos + size > Size() )
	{
		throw except::tOutOfBounds( "tBuffer", 0, Size(), getPos + size, "..\\..\\Common\\DataStore\\DataStoreBuffer.cpp", 129 );
	}

	iBuffer::const_iterator start = fBuffer.begin() + getPos;
	iBuffer::const_iterator end = start + size;

	std::copy( start, end, data );
}

// MATCH-ONLY: Read is declared inline in Common/DataStore, so the compiler emits its out-of-line
// copy (0x00428313) only for a use it cannot inline; this pointer is that use.
void (tBuffer::*gEmitBufferRead)( byte*, int32, iPos ) const = &tBuffer::Read;

}
