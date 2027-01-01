#define DATASTORE_OUT_OF_LINE_BUFFER_GET	// MATCH-ONLY: tBuffer::Get is the out-of-line copy in fn_0042A000.cpp (0x0042a31c)
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: no unit defines tBuffer::Read (0x00428313) yet; a consumer keeps the original code until one does
#define DATASTORE_OUT_OF_LINE_READ_STRING	// MATCH-ONLY: the original calls the out-of-line operator>>( std::string& ) (0x0042a397)
#include "Common/DateAndTime.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/Streamable.h"

#include <string>

nDataStore::tInput& fn_0055e108( nDataStore::tInput& input, std::string* value );

// HYPOTHESIS: the callee takes the stream and the second string-sized field.
nDataStore::tOutput& fn_0055e09c( nDataStore::tOutput& output, const std::string* value );

// nSwitch::tResponse is the response's base by RTTI; slot 2 of its vtable (0x007bb698) is the
// reader at 0x00716280. Empty lines keep the line numbers.
#include "unsorted/nSwitch__tResponse.h"







#include "unsorted/nStoredProcedureArguments__tRequestChatServerInfo__tRequestChatServerInfoResponse.h"
// The classes are in unsorted/nStoredProcedureArguments__tRequestChatServerInfo__tRequestChatServerInfoResponse.h;
// empty lines keep the line numbers.
using namespace nStoredProcedureArguments;
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x0055dab9
void fn_0055dab9() { atexit( fn_004bd431 ); }







// FUNCTION: STARFLEETOP 0x0055dac5
void tRequestChatServerInfo::tRequestChatServerInfoResponse::vfunction2( nDataStore::tOutput& output ) const
{
	( (const tDateAndTime*)this )->tDateAndTime::StreamOut( output );	// MATCH-ONLY: the linker shares this body with nSwitch::tResponse::StreamOut.
	fn_0055e09c( output << f10 << f60, (const std::string*)&f70 );	// HYPOTHESIS: 0x0055e09c's parameter type is wrong; the member is a map.
}

// FUNCTION: STARFLEETOP 0x0055dafb
void tRequestChatServerInfo::tRequestChatServerInfoResponse::vfunction3( nDataStore::tInput& input )
{

	tResponse::StreamIn( input );
	fn_0055e108( input >> f10 >> f60, (std::string*)&f70 );
}




#include "unsorted/fn_0055db31_Owner.h"












// FUNCTION: STARFLEETOP 0x0055db31
void fn_0055db31_Owner::fn_0055db31( int param_1 )
{
	f10 = *(const nChat::tServerInfo*)param_1;
}

// The implicit assignment operator of nChat::tServerInfo (0x0055db31 calls it).
// FUNCTION: STARFLEETOP 0x0055db40 ??4tServerInfo@nChat@@QAEAAV01@ABV01@@Z

#include "unsorted/fn_0055dbb1_Owner.h"











// FUNCTION: STARFLEETOP 0x0055dbb1
void fn_0055dbb1_Owner::fn_0055dbb1( const std::string& param_1 )
{
	f60.assign( param_1, 0, std::string::npos );
}


#include "unsorted/fn_0055dbc8_Owner.h"

















// FUNCTION: STARFLEETOP 0x0055dbc8
void fn_0055dbc8_Owner::fn_0055dbc8( int param_1 )
{
	f70.fn_0055dc6c( param_1 );
}

// FUNCTION: STARFLEETOP 0x0055dbd7
const std::string* fn_0055dbb1_Owner::fn_0055dbd7() const
{
	return &f60;
}

// FUNCTION: STARFLEETOP 0x0055dbdb
fn_0055dc6c_Holder* fn_0055dbc8_Owner::fn_0055dbdb()
{
	return &f70;
}
