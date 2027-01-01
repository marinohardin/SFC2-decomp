#include "unsorted/fn_00402fe2_sstream.h"
#include <string>

// The object 0x00607d61 returns; empty lines keep the line numbers.
#include "unsorted/fn_0060a54d_class.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Log/LogStream.h"
#include "unsorted/c_00546027.h"
#include "unsorted/nAsyncClientMessengerProcedures__tAcceptMessage.h"
#include "unsorted/tObject_0096eca8.h"
#include "unsorted/tRelayMessageRequest.h"
#include "unsorted/tSpecEntry.h"
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );

// The callback for message 2: shows the relayed message in each way its flags (+0x2c) ask for.
// MATCH-ONLY: the casts reach folded getters under the names they are claimed with: the address
// of +0x0c (0x0055e60f), the word at +0x2c (0x0055e617) and the word at +0x34 (0x0054deec).
// FUNCTION: STARFLEETOP 0x00601343
void nAsyncClientMessengerProcedures::tAcceptMessage::fn_00601343( const nDataStore::tBuffer* buffer )
{
	nLog::report( nLog::info << "MetaClient: kAcceptMessage" );

	nStoredProcedureArguments::tRelayMessageRequest request;
	nDataStore::tInput input( buffer );
	input >> request;

	fn_00719050();

	tMetaMessage& message = *(tMetaMessage*)( (c_00427db2&)request ).fn_0055e60f();
	if( ( (tObject_00528ddb&)message ).fn_0055e617() == 0 )
	{
		nLog::report( nLog::error << "Got a messenger message with a type of kNone" );
		throw;
	}
	if( ( (tObject_00528ddb&)message ).fn_0055e617() & 1 )
		fn_00601498( *(const std::string*)( (c_00427db2&)message ).fn_0055e60f(), ( (tSpecEntry&)message ).fn_0054deec() );
	if( ( (tObject_00528ddb&)message ).fn_0055e617() & 2 )
		fn_00601540( *(const std::string*)( (c_00427db2&)message ).fn_0055e60f(), std::string( "Messenger" ) );
	if( ( (tObject_00528ddb&)message ).fn_0055e617() & 4 )
		fn_00601557( *(const std::string*)( (c_00427db2&)message ).fn_0055e60f(), ( (tSpecEntry&)message ).fn_0054deec() );
}

// FUNCTION: STARFLEETOP 0x00601498
void nAsyncClientMessengerProcedures::tAcceptMessage::fn_00601498( const std::string& param_1, int param_2 )
{
	std::stringstream stream;
	fn_00404e8a( stream << "*** ", param_1 ) << " ***";
	fn_00607d61()->dc_QueueMessage( stream.str(), param_2 );
}

#include "unsorted/tMessageDialog.h"

tMessageDialogGlobal* fn_00600ab8();

// FUNCTION: STARFLEETOP 0x00601540
void nAsyncClientMessengerProcedures::tAcceptMessage::fn_00601540( const std::string& param_1, const std::string& param_2 )
{
	fn_00600ab8()->fn_00600b4a( param_1, 5, 1 );
}

#include "unsorted/fn_005a616c_class.h"
// The class is in unsorted/fn_005a616c_class.h; empty lines keep the line numbers.





// FUNCTION: STARFLEETOP 0x00601557
void nAsyncClientMessengerProcedures::tAcceptMessage::fn_00601557( const std::string& param_1, int param_2 )
{
	std::stringstream stream;
	fn_00404e8a( stream << "*** ", param_1 ) << " ***";
	fn_005a616c_class().fn_005a616c( stream.str(), 0, 3, 3, 0 );
}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x00601607
void fn_00601607()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a second global std::string built from the same literal; its dynamic initializer is this function.
// FUNCTION: STARFLEETOP 0x0060165c
// FUNCTION: STARFLEETOP 0x00601650
// FUNCTION: STARFLEETOP 0x0060161d
std::string g_00c39ff0 = "MessengerRelayNameC";
