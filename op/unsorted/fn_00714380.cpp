// Unit:      unsorted/fn_00714380.cpp
// Functions: 0x00714380 to 0x00714a90, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/Validate.h"
#include "Switch/ObjectDirectory.h"
#include "Switch/Switch.h"
#include "Switch/SwitchDirectory.h"
#include "unsorted/fn_0059a17e_object.h"
#include "unsorted/fn_005d8703_ptr.h"
#include "unsorted/nSwitch__tAssignCentralDirectoryID.h"
#include "unsorted/nSwitch__tGetConnectionIP.h"
#include "unsorted/nSwitch__tPing.h"
#include "unsorted/nSwitch__tPong.h"
#include "unsorted/sfcstreams.h"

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
#line 31 "fn_00714380.cpp"
}

// HYPOTHESIS: the early return. The compiler merges the two clears of fBuffer into one, but counts
// both, and with one fewer 0x00714380 does not keep zero in ebx as the original does.
inline nDataStore::tBuffer* nDataStore::tInput::Close( bool cleanUpBuffer )
{
	tBuffer* buffer = const_cast<tBuffer*>( fBuffer );
	if( fBuffer != NULL )
	{
		if( cleanUpBuffer )
		{
			delete buffer;
			fBuffer = NULL;
			return NULL;
		}
		fBuffer = NULL;
	}
	return buffer;
}

// The SDK defines this constructor inline; SmartPtr.h only declares it.
template <class tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( tnPtr* pObject ) :
	tConstSmartPtr<tnPtr>( pObject )
{
}

// HYPOTHESIS: the handler for message type 1: gives the object directory the central directory's
// address. The message is the data store buffer the reader takes.
// MATCH-ONLY: the linker folded the smart pointer's getter with another of the same code; the cast
// reaches it under the name the symbol table has, tSFCStream::mGetVersionNumber (0x006d2800).
// FUNCTION: STARFLEETOP 0x00714380
void nSwitch::tSwitch::fn_00714380( void* message )
{
	tAssignCentralDirectoryID assign;
	nDataStore::tInput input( (const nDataStore::tBuffer*)message );
	input >> assign;

	( (tObjectDirectory*)( (tSFCStream&)f_b4 ).mGetVersionNumber() )->fn_slot12( new tAddress( assign.field_10 ) );
}

// The destructor of the request with the central directory's ID; the compiler generates it.
// FUNCTION: STARFLEETOP 0x00714500 ??1tAssignCentralDirectoryID@nSwitch@@UAE@XZ

// Its deleting destructor, which the vftable holds.
// FUNCTION: STARFLEETOP 0x00714550 ??_GtAssignCentralDirectoryID@nSwitch@@UAEPAXI@Z

// MATCH-ONLY: the pointer 0x00714190 returns and the string 0x0059a17e returns, under names of their
// own whose destructors 0x00714570 expands; under their own names the unit would emit copies of the
// two destructors (0x005d8703, 0x005f762d) unlike the original's. The two view classes declare the
// callees with these results: a cast of the member's address costs the match.
class fn_00714570_ptr : public tSmartPtr< tRefCount >
{
public:
	~fn_00714570_ptr() {}
};

class fn_00714570_string : public std::string
{
public:
	~fn_00714570_string() {}
};

class fn_00714570_switch : public nSwitch::tSwitch
{
public:
	fn_00714570_ptr fn_00714190( int32u switchID );
};

class fn_00714570_object : public fn_0059a17e_object
{
public:
	fn_00714570_string fn_0059a17e();
};

// HYPOTHESIS: the handler for message type 2: answers a request for a connection's IP address.
// The message is the data store buffer the reader takes.
// FUNCTION: STARFLEETOP 0x00714570
void nSwitch::tSwitch::fn_00714570( void* message )
{
	tGetConnectionIP request;
	nDataStore::tInput input( (const nDataStore::tBuffer*)message );
	input >> request;

	fn_00714570_ptr connection = ( (fn_00714570_switch*)this )->fn_00714190( request.field_58 );
	tGetConnectionIP::tResponse response( request.field_58, ( (fn_00714570_object*)connection.Get() )->fn_0059a17e() );
	fn_00714020( &request.field_0c, request.field_54, &response );
}

// The request's destructor; the compiler generates it.
// FUNCTION: STARFLEETOP 0x00714750 ??1tGetConnectionIP@nSwitch@@UAE@XZ

// HYPOTHESIS: the handler for message type 3: gives the switch directory the answer to a request for
// a connection's IP address. The message is the data store buffer the reader takes.
// FUNCTION: STARFLEETOP 0x007147f0
void nSwitch::tSwitch::fn_007147f0( void* message )
{
	tGetConnectionIP::tResponse response;
	nDataStore::tInput input( (const nDataStore::tBuffer*)message );
	input >> response;

	f_b8.Get()->fn_00720b30( response.m_0c, response.m_10 );
}

// HYPOTHESIS: the handler for message type 4: answers a ping with a pong. The message is the data
// store buffer the reader takes.
// FUNCTION: STARFLEETOP 0x00714900
void nSwitch::tSwitch::fn_00714900( void* message )
{
	tPing ping;
	nDataStore::tInput input( (const nDataStore::tBuffer*)message );
	input >> ping;

	fn_00714020( &ping.field_0c, 5, &tPong() );
}

// The destructor of the ping; the compiler generates it.
// FUNCTION: STARFLEETOP 0x00714a40 ??1tPing@nSwitch@@UAE@XZ
