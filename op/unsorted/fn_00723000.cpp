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

// The SDK defines these members of the reader inline; the handler below expands them. The check
// names the original's file and line.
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

// MATCH-ONLY: the writer under a name of its own, with the SDK's inline constructor and destructor,
// which the original expands; under the writer's name the unit would emit a copy of ~tOutput
// (0x0053b307) unlike the original's. The check names the original's file and line.
class fn_007232f0_output
{
public:
	fn_007232f0_output( int32u initSize ) :
		fOutputFlags( tFlags::Get() ),
		fCleanUpBuffer( true ),
		fBuffer( new nDataStore::tBuffer( initSize ) )
	{
		if( !fBuffer )
		{
			nException::tValidationFailed failed( "fBuffer", "..\\Common\\DataStore\\DataStoreOutput.cpp", 33 );
			failed.ReportException();
		}
	}
	~fn_007232f0_output()
	{
		Get().Close( fCleanUpBuffer );
	}
	nDataStore::tOutput& Get()
	{
		return *(nDataStore::tOutput*)this;
	}
	const nDataStore::tBuffer* GetBuffer() const
	{
		return fBuffer;
	}

private:
	struct tFlags : public nDataStore::tOutput
	{
		static iOutputFlags Get() { return fDefaultOutputFlags; }
	};

	int32u					fOutputFlags;
	bool					fCleanUpBuffer;
	nDataStore::tBuffer*	fBuffer;
};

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

	fn_007232f0_output output( 0UL );
	output.Get() << response;
	tSwitch::fn_00713b20()->fn_00714000( message.vfunction8().Get(), ( (tString&)message ).mStrLen(), (const nDataStore::tStreamable*)output.GetBuffer() );
}

// The destructor of the request for a unique name; the compiler generates it.
// FUNCTION: STARFLEETOP 0x00723630 ??1tFindUniqueName@nSwitch@@UAE@XZ

}
