#define DATASTORE_OUT_OF_LINE_BUFFER_GET
// Unit:      unsorted/nStoredProcedureArguments__tNotifyEvent.cpp
// Functions: 0x0055f19d to 0x0055f23c, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tNotifyEvent.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0055f19d
tNotifyEvent::tNotifyEvent()
{
}

// FUNCTION: STARFLEETOP 0x0055f1cd
tNotifyEvent::tNotifyEvent( int32 a, int32 b, int32 c )
{
	*(int32 *)&field_0c[0] = a;
	*(int8u *)&field_0c[4] = (int8u)b;
	*(int32 *)&field_0c[8] = c;
}

// FUNCTION: STARFLEETOP 0x0055f1b1
// FUNCTION: STARFLEETOP 0x0055f1f8
tNotifyEvent::~tNotifyEvent()
{
}

// FUNCTION: STARFLEETOP 0x0055f203
void tNotifyEvent::StreamOut( nDataStore::tOutput& output ) const
{
	output << *(int32u *)&field_0c[0] << *(int8u *)&field_0c[4] << *(int32u *)&field_0c[8];
}

// FUNCTION: STARFLEETOP 0x0055f23c
void tNotifyEvent::StreamIn( nDataStore::tInput& input )
{
	nDataStore::tInput& in = input >> *(int32 *)&field_0c[0];
	*(int8u *)&field_0c[4] = in.Get();
	in >> *(int32 *)&field_0c[8];
}

}
