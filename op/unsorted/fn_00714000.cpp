// Unit:      unsorted/fn_00714000.cpp
// Functions: 0x00714000 to 0x00714190, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define SWITCH_UNNAMED_MEMBERS 1
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/Exceptions/Validate.h"
#include "Switch/Switch.h"
#include "Switch/SwitchDirectory.h"

template<> void std::vector< byte >::reserve( size_type _N );	// defined in unsorted/fn_0053B000.cpp

// The SDK defines these members of the buffer and its writer inline; the send below expands them.
inline nDataStore::tBuffer::tBuffer( iBufferSize initSize )
{
	fBuffer.reserve( initSize );
}

inline nDataStore::tOutput::tOutput( int32u initSize )
	: fOutputFlags( fDefaultOutputFlags ), fCleanUpBuffer( true )
{
	fBuffer = new tBuffer( initSize );
	// The inlined SDK assertion retains DataStoreOutput.cpp as its source.
	if( !fBuffer )
	{
		nException::tValidationFailed failed( "fBuffer", "..\\Common\\DataStore\\DataStoreOutput.cpp", 33 );
		failed.ReportException();
	}
}

inline nDataStore::tBuffer* nDataStore::tOutput::Close( bool cleanUpBuffer )
{
	tBuffer* buffer = fBuffer;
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

inline nDataStore::tOutput::~tOutput()
{
	Close( fCleanUpBuffer );
}

inline const nDataStore::tBuffer* nDataStore::tOutput::GetBuffer() const
{
	return fBuffer;
}

// FUNCTION: STARFLEETOP 0x00714000
void nSwitch::tSwitch::fn_00714000( tAddress* destination, int flags, const nDataStore::tStreamable* object )
{
	f_b8.Get()->fn_0071faa0( destination, flags, object );
}

// Writes the object into a buffer of its own and sends the buffer.
// MATCH-ONLY: the cast; the buffer is what 0x00714000 is given here, and its claimed symbol
// declares the parameter as a streamable object.
// FUNCTION: STARFLEETOP 0x00714020
void nSwitch::tSwitch::fn_00714020( tAddress* destination, int flags, const nDataStore::tStreamable* object )
{
	nDataStore::tOutput output;
	output << *object;
	fn_00714000( destination, flags, (const nDataStore::tStreamable*)output.GetBuffer() );
}

// FUNCTION: STARFLEETOP 0x00714130
std::list< tCallback< long >* >::iterator nSwitch::tSwitch::fn_00714130( tCallback< long >* callback )
{
	return f_b8.Get()->fn_0071fe60( callback );
}

// The classes are in unsorted/fn_00714170_owner.h; empty lines keep the line numbers.
#include "unsorted/fn_00714170_owner.h"

































// FUNCTION: STARFLEETOP 0x00714170
void fn_00714170_owner::fn_00714170()
{
	m_b4->vfunction19();
}

// The classes are in unsorted/fn_00714180_owner.h; empty lines keep the line numbers.
#include "unsorted/fn_00714180_owner.h"


































// FUNCTION: STARFLEETOP 0x00714180
void fn_00714180_owner::fn_00714180()
{
	m_b4->vfunction20();
}

#include "unsorted/fn_005d8703_ptr.h"

// FUNCTION: STARFLEETOP 0x00714190
fn_005d8703_ptr nSwitch::tSwitch::fn_00714190( int32u switchID )
{
	return f_b8.Get()->fn_00720540( switchID );
}
