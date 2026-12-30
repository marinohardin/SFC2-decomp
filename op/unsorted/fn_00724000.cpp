// Unit:      unsorted/fn_00724000.cpp
// Functions: 0x00724fc0 to 0x00724fc0, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)
#include "unsorted/fn_0041a2f0_ostream.h"	// MATCH-ONLY: the stream's members are called, never emitted here
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Log/LogStream.h"
#include "unsorted/nSwitch__tProxyObjectDirectory.h"
#include "unsorted/nSwitch__tFindUniqueName.h"

// HYPOTHESIS: 0x00716040 writes an address to a stream, like an operator<<; not recovered.
std::ostream& __cdecl fn_00716040( std::ostream& stream, int32u* address );

// The SDK defines the reader's constructor and Close inline; the handler below expands both.
// The check names the original's file and line; the numbering is restored after it.
inline nDataStore::tInput::tInput( const tBuffer* buffer ) :
	fInputFlags( fDefaultInputFlags ),
	fCleanUpBuffer( false ),
	fGetPos( 0 ),
	fBuffer( buffer )
{
#line 43 "..\\Common\\DataStore\\DataStoreInput.cpp"
	validate( fBuffer );
#line 26 "fn_00724000.cpp"
}

inline nDataStore::tBuffer* nDataStore::tInput::Close( bool cleanUpBuffer )
{
	tBuffer* buffer = const_cast<tBuffer*>( fBuffer );
	if( fBuffer != NULL )
	{
		if( cleanUpBuffer )
		{
			delete buffer;
			buffer = NULL;
		}
		fBuffer = NULL;
	}
	return buffer;
}

// HYPOTHESIS: slot 26 returns a smart pointer by value, which is dropped here; ObjectDirectory.h
// declares such a result as the hidden argument, so the release is written out.
// FUNCTION: STARFLEETOP 0x00724fc0
void nSwitch::tProxyObjectDirectory::fn_00724fc0( const nDataStore::tBuffer* buffer )
{
	tFindUniqueName::tResponse message;
	nDataStore::tInput input( buffer );
	input >> message;

	int32u result;
	fn_slot26( &result, (int32u)&message.field_0c, (int32u)&message.field_3c );
	if( result != NULL )
	{
		( (tAddress*)result )->Release();
	}

	fn_00716040( nLog::info, (int32u*)&message.field_0c ) << " found under SwitchID: " << message.field_3c.fn_00717300() << " and ObjectID: " << message.field_3c.fn_00717440() << nLog::report;
}
