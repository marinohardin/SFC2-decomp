#include "unsorted/nStoredProcedureArguments__tCreateAICharactersRequest__tCreateAICharactersResponse.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/nSwitch__tAddress.h"

namespace nDataStore
{
tOutput& operator<<( tOutput& output, const std::vector< tAICharacterParameters >& value );
tInput& operator>>( tInput& input, std::vector< tAICharacterParameters >& value );
}

// Defined in unsorted/fn_00552000.cpp (0x00552793).
namespace std { template<> void _Construct( tAICharacterParameters * _P, const tAICharacterParameters & _V ); }

using namespace nStoredProcedureArguments;

// FUNCTION: STARFLEETOP 0x00551dd2
tCreateAICharactersRequest::tCreateAICharactersRequest()
{
}

// FUNCTION: STARFLEETOP 0x00551df8 ??_GtCreateAICharactersRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor: the original's stores no vftable, so the class declares none.
// FUNCTION: STARFLEETOP 0x00551e14 ??1tCreateAICharactersRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00551e49
tCreateAICharactersRequest::tCreateAICharactersRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, std::vector< tAICharacterParameters > param_3 )
	: tRequestWithResponse( replyAddress, param_2 ), field_18( param_3 )
{
}

// FUNCTION: STARFLEETOP 0x00551ec0
void tCreateAICharactersRequest::fn_00551ec0( std::vector< tAICharacterParameters > value )
{
	field_18 = value;
}

// FUNCTION: STARFLEETOP 0x00551ef4
void tCreateAICharactersRequest::fn_00551ef4( const tAICharacterParameters* first, const tAICharacterParameters* last )
{
	field_18.assign( first, last );
}

// FUNCTION: STARFLEETOP 0x00551f07
void tCreateAICharactersRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	output << field_18;
}

// FUNCTION: STARFLEETOP 0x00551f26
void tCreateAICharactersRequest::StreamIn( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	input >> field_18;
}
