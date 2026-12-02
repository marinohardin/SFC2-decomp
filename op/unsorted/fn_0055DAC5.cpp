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

namespace nSwitch
{
// HYPOTHESIS: only the member this unit calls is declared; the class is not known yet.
class tAssignSwitchID
{
public:
	virtual void vfunction3( nDataStore::tInput& input );
};
}

namespace nStoredProcedureArguments
{
namespace tRequestChatServerInfo
{

class tRequestChatServerInfoResponse : public tDateAndTime
{
public:
	virtual void vfunction2( nDataStore::tOutput& output ) const;
	virtual void vfunction3( nDataStore::tInput& input );

protected:
	// HYPOTHESIS: a streamable sub-object of 0x50 bytes; its class is not known yet.
	char f10[0x50];
	std::string f60;
	std::string f70;
};

// FUNCTION: STARFLEETOP 0x0055dac5
void tRequestChatServerInfoResponse::vfunction2( nDataStore::tOutput& output ) const
{
	tDateAndTime::StreamOut( output );
	fn_0055e09c( output << *(const nDataStore::tStreamable*)f10 << f60, &f70 );
}

// FUNCTION: STARFLEETOP 0x0055dafb
void tRequestChatServerInfoResponse::vfunction3( nDataStore::tInput& input )
{
	// HYPOTHESIS: the original calls the Switch library's date reader (0x00716280), not tDateAndTime::StreamIn.
	( (nSwitch::tAssignSwitchID*)this )->tAssignSwitchID::vfunction3( input );
	fn_0055e108( input >> *(nDataStore::tStreamable*)f10 >> f60, &f70 );
}

}
}

// HYPOTHESIS: the sub-object at +0x10 and its owner are of unknown classes.
class fn_0055db40_Holder
{
public:
	void fn_0055db40( int param_1 );
};

class fn_0055db31_Owner
{
public:
	void fn_0055db31( int param_1 );

protected:
	char f00[0x10];
	fn_0055db40_Holder f10;
};

// FUNCTION: STARFLEETOP 0x0055db31
void fn_0055db31_Owner::fn_0055db31( int param_1 )
{
	f10.fn_0055db40( param_1 );
}

// HYPOTHESIS: a class holding a string; the class is not known yet.
class fn_0055dbb1_Owner
{
public:
	void fn_0055dbb1( const std::string& param_1 );
	const std::string* fn_0055dbd7() const;

protected:
	char f00[0x60];
	std::string f60;
};

// FUNCTION: STARFLEETOP 0x0055dbb1
void fn_0055dbb1_Owner::fn_0055dbb1( const std::string& param_1 )
{
	f60.assign( param_1, 0, std::string::npos );
}


// HYPOTHESIS: a class whose member forwards to the member at 0x0055dc6c.
class fn_0055dc6c_Holder
{
public:
	void fn_0055dc6c( int param_1 );
};

class fn_0055dbc8_Owner
{
public:
	void fn_0055dbc8( int param_1 );
	fn_0055dc6c_Holder* fn_0055dbdb();

protected:
	char f00[0x70];
	fn_0055dc6c_Holder f70;
};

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
