// Unit:      Common/Debug/CallStack.cpp
// Functions: 0x007111f0 to 0x007120a0, 12 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   sdk-release (harness/units.json)

#define DATASTORE_INLINE_NUMBER_WRITE	// MATCH-ONLY: StreamOut inlines the int32u write
#include "Common/Thread/Thread.h"
#include "Common/DataStore/DataStoreOutput.h"

// FUNCTION: STARFLEETOP 0x00711450
tCallStack::tCallStack( bool recordCurStack )
	: fCallStackSize( 0 )
{
	if( recordCurStack )
		BuildCallStack();
}

// FUNCTION: STARFLEETOP 0x007114d0
// FUNCTION: STARFLEETOP 0x007114f0
tCallStack::~tCallStack()
{
}

// FUNCTION: STARFLEETOP 0x00711550
tCallStack& tCallStack::operator=( const tCallStack& copy )
{
	if( this != &copy )
	{
		ClearStackInfo();

		for( int32u i = 0; i < copy.fCallStackSize; i++ )
		{
			fCallStack[fCallStackSize] = copy.fCallStack[i];
			fCallStackSize++;
		}
	}

	return *this;
}

// FUNCTION: STARFLEETOP 0x00711700
void tCallStack::StreamOut( nDataStore::tOutput& output ) const
{
	output << fCallStackSize;

	for( int32u i = 0; i < fCallStackSize; i++ )
	{
		output << fCallStack[i];
	}
}
