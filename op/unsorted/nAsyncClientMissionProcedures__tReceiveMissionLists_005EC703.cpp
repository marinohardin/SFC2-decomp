// Unit:      unsorted/nAsyncClientMissionProcedures__tReceiveMissionLists_005EC703.cpp
// Functions: 0x005ec703 to 0x005ec703, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Log/LogStream.h"
#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/ChooseMissionRequest.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_005d8e6f_owner.h"
#include "unsorted/fn_005ed4c3_owner.h"
#include "unsorted/fn_005ed4ca_owner.h"
#include "unsorted/fn_005ee1f6_owner.h"
#include "unsorted/fn_007168e0_access.h"
#include "unsorted/nAsyncClientMissionProcedures__tReceiveMissionLists.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tMetaClientMissionPanelCreator.h"
#include "unsorted/tObject_0092deb4.h"

class tMatchedMission;
tMatchedMission *fn_005edc3b();

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_00531000.cpp does.
template<> inline tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>( this )->Done();
}

namespace nAsyncClientMissionProcedures
{

// HYPOTHESIS: the callback for the message that carries the missions offered: hands the panel the
// address to answer to and the missions, or, when one of the panel's flags is set, answers -2 with
// the character's identifier.
// MATCH-ONLY: the linker folded several getters this calls with others of the same code; the casts
// reach them under the names the symbol table has: the request's flag (+0x0c, 0x007168e0), its
// vfunction9 (+0x14, 0x00716950), the smart pointer's operator* (0x005d8e6f) and the access
// pointer's operator* (0x00604259).
// FUNCTION: STARFLEETOP 0x005ec703
void tReceiveMissionLists::fn_005ec703( const nDataStore::tBuffer* buffer )
{
	nLog::info << "MetaClient: kReceiveMissionLists" << nLog::report;

	nStoredProcedureArguments::tChooseMissionRequest request;
	nDataStore::tInput input( buffer );
	input >> request;

	fn_00719050();
	if( ( (fn_005ed4c3_owner*)fpMetaClientMissionPanel )->fn_005ed4c3() || ( (fn_005ed4ca_owner*)fpMetaClientMissionPanel )->fn_005ed4ca() )
	{
		if( ( (fn_007168e0_access&)request ).fn_007168e0() )
		{
			nStoredProcedureArguments::tChooseMissionRequest::tChooseMissionResponse response( -2,
				( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042a9ba(), false, 0 );
			field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
		}
		vfunction3();
		return;
	}

	if( ( (fn_007168e0_access&)request ).fn_007168e0() )
		( (tMetaClientMissionPanel*)fpMetaClientMissionPanel )->fn_005ed469( *(nSwitch::tAddress*)( (fn_005d8e6f_owner&)request.vfunction8() ).fn_005d8e6f(), ( (tString&)request ).mStrLen() );
	else
		( (tMetaClientMissionPanel*)fpMetaClientMissionPanel )->fn_005ed469( nSwitch::tAddress(), 0 );
	( (fn_005ee1f6_owner*)fn_005edc3b() )->fn_005ef0ad( request.fValue );
	( (tMetaClientMissionPanel*)fpMetaClientMissionPanel )->fn_005ed3af( request.fSelections, request.fFlag );
}

}
