// Unit:      unsorted/nAsyncClientMapProcedures__tGetEmpireInfo_005DF816.cpp
// Functions: 0x005df816 to 0x005df925, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Source/MetaClient/MetaClientMap/AsyncClientMapProcedures/nAsyncClientMapProcedures__tGetEmpireInfo.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_0054ba13_owner.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tGetPoliticalTensionResponse.h"
#include "unsorted/tMetaClientMapPanel.h"
#include "unsorted/tObject_005d27f1.h"
#include "unsorted/tObject_0092deb4.h"

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_00531000.cpp does.
template<> inline tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>( this )->Done();
}

// Reads an empire's number and asks the map server for the political tension between it and the
// empire of the player's character.
// HYPOTHESIS: what the two numbers of the request mean.
// MATCH-ONLY: the casts reach folded functions under the names the symbol table has: the stream
// operator (0x00535998), the procedure's address (0x00719490) and the pointer's operator*
// (0x00604259); 0x005d27f1 is tAddressMgr's Instance, claimed as a free function.
// FUNCTION: STARFLEETOP 0x005df816
void nAsyncClientMapProcedures::tGetEmpireInfo::fn_005df816( const nDataStore::tBuffer* buffer )
{
	nLog::info << "MetaClient: kGetEmpireInfo" << nLog::report;

	nDataStore::tInput input( buffer );
	input >> (float&)field_48;

	fn_00719050();

	nStoredProcedureArguments::tGetPoliticalTensionRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 9 ),
		( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042aa4b(), field_48 );
	field_1c->fn_00714020( ( (tAddressMgr*)fn_005d27f1() )->GetMapRelayAddress().Get(), 0x12, &request );
}

// Shows the political tension the map server answers with on the map panel.
// HYPOTHESIS: fRelay is the map panel, by the member called on it.
// MATCH-ONLY: the response's getter of its text (+0x10) is claimed on an unnamed class.
// FUNCTION: STARFLEETOP 0x005df925
void nAsyncClientMapProcedures::tGetEmpireInfo::fn_005df925( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tGetPoliticalTensionRequest::tGetPoliticalTensionResponse response;
	input >> response;

	fn_00719050();

	( (tMetaClientMapPanel*)fRelay )->fn_005e8140( field_48, ( (const fn_0054ba13_owner&)response ).fn_0054ba13() );
}
