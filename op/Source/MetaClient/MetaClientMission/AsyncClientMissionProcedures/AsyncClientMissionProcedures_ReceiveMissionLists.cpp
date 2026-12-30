// Unit:      Source/MetaClient/MetaClientMission/AsyncClientMissionProcedures/AsyncClientMissionProcedures_ReceiveMissionLists.cpp
// Functions: 0x005ec60e to 0x005ec60e, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/fn_0060a54d_class.h"
#include "unsorted/tPanelMgr.h"
#include "unsorted/nAsyncClientMissionProcedures__tReceiveMissionLists.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Empty lines keep the validates on the original's lines, 44 and 45.
















namespace nAsyncClientMissionProcedures
{

// FUNCTION: STARFLEETOP 0x005ec60e
tReceiveMissionLists::tReceiveMissionLists( void* relay ) :
	fpMetaClientMissionPanel( ( (tPanelMgr *)fn_00607d61() )->dc_GetMissionPanel() ),
	fpMissionRelayC( relay )
{
	validate( fpMetaClientMissionPanel );
	validate( fpMissionRelayC );
	fn_00718f10( 4, new tMemberCallback<tReceiveMissionLists,const nDataStore::tBuffer*>( this, fn_005ec703 ) );
	fn_00719050();
}

};
