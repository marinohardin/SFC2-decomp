// Unit:      unsorted/nAsyncMapProcedures__tMoveAccepted_005AE07C.cpp
// Functions: 0x005ae07c to 0x005ae2a5, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <windows.h>
#include <time.h>
#include <string>
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/BaseException.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_005b76c9_class.h"
#include "unsorted/fn_00715500_Object.h"
#include "unsorted/nAsyncMapProcedures__tMoveAccepted.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/tCurrentTime.h"	// tCurrentTime, whose name 0x0055f269 has
#include "unsorted/tMetaClientMapPanel.h"	// tMetaClientMapQueue, whose name 0x0058c2e1 has
#include "unsorted/tSpecEntry.h"

// HYPOTHESIS: the string unsorted/fn_005ADEF0.cpp defines; its name is not known.
extern std::string g_00c38808;

unsigned char* __fastcall fn_0055b083( unsigned char* object );

// The callback for message 7, the accepted move: tells the client how many seconds the move takes,
// waits that long and sends the request for the move itself, whose answer is message 8.
// HYPOTHESIS: the response's number (+0x34) is the time the move ends and its text (+0x38) the
// client's name.
// MATCH-ONLY: the casts reach the response's folded getters (the identifier at +0x10, the hex at
// +0x20, the number at +0x34, the text at +0x38, the result at +0x0c), the name's assignment
// (0x00715500) and the procedure's address (0x00719490) by the names the symbol table has.
// FUNCTION: STARFLEETOP 0x005ae07c
void nAsyncMapProcedures::tMoveAccepted::fn_005ae07c( const nDataStore::tBuffer* buffer )
{
	typedef nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse tIDOwner;

	nDataStore::tInput input( buffer );
	input >> field_48;

	fn_00719050();

	( (fn_00715500_Object*)&field_90 )->fn_00715500( (int32u)&nSwitch::tUniqueName( g_00c38808, *(const std::string*)fn_0055b083( (unsigned char*)&field_48 ) ) );

	double delay = difftime( ( (tSpecEntry&)field_48 ).fn_0054deec(), time( NULL ) );
	if( delay < 0 )
		delay = 0;

	nStoredProcedureArguments::tMetaMapMoveRequest::tMetaMapMoveResponse response(
		*(const nDatabase::tID*)( (tIDOwner&)field_48 ).fn_0058c2e1(),
		(const tHexPoint&)( (tSpecEntry&)field_48 ).fn_0055d2b3(), (int32)delay, "" );
	response.fn_00716310( (int32)( (nException::tBaseException&)field_48 ).tBaseException::GetFile() );
	field_1c->fn_00714020( nSwitch::tSwitch::fn_00713b20()->fn_00713fd0( field_90 ).Get(), 4, &response );

	Sleep( (DWORD)( delay * 1000 ) );

	nStoredProcedureArguments::tMetaMapMoveRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 8 ),
		*(const nDatabase::tID*)( (tIDOwner&)field_48 ).fn_0058c2e1(), tHexPoint(), 0 );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x30, &request );
}

// The callback for message 8, the answer to the move: gives the map controller the character's new
// hex and passes the result on to the client, with no time left.
// HYPOTHESIS: field_44 is the map controller, which 0x005b89d8 is claimed on as fn_005b76c9_class.
// MATCH-ONLY: the casts reach the response's folded getters, as in 0x005ae07c above, and the hex's
// first coordinate (0x0055f269) by the names the symbol table has.
// FUNCTION: STARFLEETOP 0x005ae2a5
void nAsyncMapProcedures::tMoveAccepted::fn_005ae2a5( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tMetaMapMoveRequest::tMetaMapMoveResponse moved;
	input >> moved;

	fn_00719050();

	( (fn_005b76c9_class*)field_44 )->fn_005b89d8( (const nDatabase::tID&)( (tMetaClientMapQueue&)moved ).fn_0058c2e1(),
		( (tCurrentTime&)( (tSpecEntry&)moved ).fn_0055d2b3() ).fn_0055f269(),
		( (const tHexPoint&)( (tSpecEntry&)moved ).fn_0055d2b3() ).fn_005e8f21() );

	nStoredProcedureArguments::tMetaMapMoveRequest::tMetaMapMoveResponse response(
		(const nDatabase::tID&)( (tMetaClientMapQueue&)moved ).fn_0058c2e1(),
		(const tHexPoint&)( (tSpecEntry&)moved ).fn_0055d2b3(), 0, "" );
	response.fn_00716310( (int32)( (nException::tBaseException&)moved ).tBaseException::GetFile() );
	field_1c->fn_00714020( nSwitch::tSwitch::fn_00713b20()->fn_00713fd0( field_90 ).Get(), 4, &response );
}
