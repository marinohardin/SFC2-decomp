// Unit:      Source/MetaClient/MetaClientMission/AsyncClientMissionProcedures/AsyncClientMissionProcedures_PlayNewMissionMsg.cpp
// Functions: 0x005ec164 to 0x005ec164, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncClientMissionProcedures__tPlayNewMissionMsg.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Empty lines keep the validates on the original's lines, 37 and 38.











namespace nAsyncClientMissionProcedures
{

// FUNCTION: STARFLEETOP 0x005ec164
tPlayNewMissionMsg::tPlayNewMissionMsg( void* relay, void* ctrl ) :
	field_44( relay ),
	field_48( ctrl )
{
	validate( relay );
	validate( ctrl );
	fn_00718f10( 3, new tMemberCallback<tPlayNewMissionMsg,const nDataStore::tBuffer*>( this, fn_005ec24f ) );
	fn_00719050();
}

};
