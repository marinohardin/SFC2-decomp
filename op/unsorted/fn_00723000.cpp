// Unit:      unsorted/fn_00723000.cpp
// Functions: 0x007232f0 to 0x00723630, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/Exceptions/Validate.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_00715500_Object.h"
#include "unsorted/fn_00727690_objm30.h"
#include "unsorted/nSwitch__tCentralObjectDirectory.h"
#include "unsorted/nSwitch__tFindUniqueName.h"

// The SDK defines these members of the reader and the writer inline; the handler below expands
// them. The checks name the original's files and lines.
inline nDataStore::tInput::tInput( const tBuffer* buffer ) :
	fInputFlags( fDefaultInputFlags ),
	fCleanUpBuffer( false ),
	fGetPos( 0 ),
	fBuffer( buffer )
{
	if( !fBuffer )
	{
		nException::tValidationFailed failed( "fBuffer", "..\\Common\\DataStore\\DataStoreInput.cpp", 43 );
		failed.ReportException();
	}
}

// HYPOTHESIS: the pointer is cleared in each arm: with one store after them the handler below does
// not keep its zero in a register, as the original does.
inline nDataStore::tBuffer* nDataStore::tInput::Close( bool cleanUpBuffer )
{
	tBuffer* buffer = NULL;
	if( fBuffer != NULL )
	{
		if( cleanUpBuffer )
		{
			delete const_cast<tBuffer*>( fBuffer );
			fBuffer = NULL;
		}
		else
		{
			buffer = const_cast<tBuffer*>( fBuffer );
			fBuffer = NULL;
		}
	}
	return buffer;
}

inline nDataStore::tOutput::tOutput( int32u initSize ) :
	fOutputFlags( fDefaultOutputFlags ),
	fCleanUpBuffer( true ),
	fBuffer( new tBuffer( initSize ) )
{
	if( !fBuffer )
	{
		nException::tValidationFailed failed( "fBuffer", "..\\Common\\DataStore\\DataStoreOutput.cpp", 33 );
		failed.ReportException();
	}
}

inline nDataStore::tOutput::~tOutput()
{
	Close( fCleanUpBuffer );
}

inline const nDataStore::tBuffer* nDataStore::tOutput::GetBuffer() const
{
	return fBuffer;
}

namespace nSwitch
{

// Answers a request for a unique name with the address the directory keeps for it.
// MATCH-ONLY: the casts name the callees by the classes that claim them: the name's assignment
// (0x00715500), the address's (0x00716ff0) and the request's vfunction9 (0x00716950, folded with
// a getter of tString). 0x00714000 is declared with a tStreamable, but gets the writer's buffer.
// FUNCTION: STARFLEETOP 0x007232f0
void tCentralObjectDirectory::fn_007232f0( const nDataStore::tBuffer* buffer )
{
	tFindUniqueName message;
	nDataStore::tInput input( buffer );
	input >> message;

	tConstSmartPtr<tAddress> address = fn_slot21( message.field_18, (int32u)message.vfunction8().Get() );
	if( const_cast<tAddress*>( address.Get() )->fn_00717950() )
		return;

	tFindUniqueName::tResponse response;
	( (fn_00715500_Object*)&response.field_0c )->fn_00715500( (int32u)&message.field_18 );
	( (fn_00727690_objm30*)&response.field_3c )->fn_00716ff0( (int)address.Get() );

	nDataStore::tOutput output( 0UL );
	output << response;
	tSwitch::fn_00713b20()->fn_00714000( message.vfunction8().Get(), ( (tString&)message ).mStrLen(), (const nDataStore::tStreamable*)output.GetBuffer() );
}

}
