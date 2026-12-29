// Unit:      unsorted/nAsyncClientHelpListProcedures__tGetEmpireInfo_00604644.cpp
// Functions: 0x00604644 to 0x00604764, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Source/MetaClient/MetaClientHelpList/AsyncClientHelpListProcedures/nAsyncClientHelpListProcedures__tGetEmpireInfo.h"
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
#include "unsorted/tMetaClientHelpListPanelCreator.h"
#include "unsorted/tObject_005d27f1.h"
#include "unsorted/tObject_0092deb4.h"

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/nAsyncClientMapProcedures__tGetEmpireInfo_005DF816.cpp does.
template<> inline tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>( this )->Done();
}

// Reads an empire's number and asks the map server for the political tension between it and the
// empire of the player's character; a negative number ends the procedure instead.
// HYPOTHESIS: what the two numbers of the request mean.
// MATCH-ONLY: the casts reach folded functions under the names the symbol table has: the stream
// operator (0x00535998), the procedure's address (0x00719490) and the pointer's operator*
// (0x00604259); 0x005d27f1 is tAddressMgr's Instance, claimed as a free function.
// FUNCTION: STARFLEETOP 0x00604644
void nAsyncClientHelpListProcedures::tGetEmpireInfo::fn_00604644( const nDataStore::tBuffer* buffer )
{
	nLog::info << "MetaClient: kGetEmpireInfo" << nLog::report;

	nDataStore::tInput input( buffer );
	input >> (float&)field_48;

	if( field_48 < 0 )
	{
		vfunction3();
		return;
	}

	fn_00719050();

	nStoredProcedureArguments::tGetPoliticalTensionRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 3 ),
		( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042aa4b(), field_48 );
	field_1c->fn_00714020( ( (tAddressMgr*)fn_005d27f1() )->GetMapRelayAddress().Get(), 0x12, &request );
}

// Passes the political tension the map server answers with to the help list panel.
// HYPOTHESIS: fRelay is the help list panel, which passes itself to the constructor.
// MATCH-ONLY: the response's getter of its text (+0x10) is claimed on an unnamed class.
// FUNCTION: STARFLEETOP 0x00604764
void nAsyncClientHelpListProcedures::tGetEmpireInfo::fn_00604764( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tGetPoliticalTensionRequest::tGetPoliticalTensionResponse response;
	input >> response;

	fn_00719050();

	( (tMetaClientHelpListPanel*)fRelay )->fn_00605c6b( field_48, ( (const fn_0054ba13_owner&)response ).fn_0054ba13() );
}
