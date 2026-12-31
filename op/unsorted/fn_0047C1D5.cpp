// Unit:      unsorted/fn_0047C1D5.cpp
// Functions: 0x0047c1d5 to 0x0047c1d5, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "Common/MemberCallback.h"
#include "unsorted/tState_SingleCampaignScreen.h"

// The SDK's template bodies, which Common/Callback.h and Common/MemberCallback.h leave to the
// units that instantiate them.
template< typename tnResult >
tCallback<tnResult>::~tCallback()
{}

template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// HYPOTHESIS: a global matrix at 0x00914148; its name is not known.
// FUNCTION: STARFLEETOP 0x0047c1b2
// FUNCTION: STARFLEETOP 0x0047c1c3
tMatrix g_00914148;

namespace tState_Namespace_SingleCampaignScreen
{

// FUNCTION: STARFLEETOP 0x0047c1d5
tState_SingleCampaignScreen::tState_SingleCampaignScreen()
	: field_00c( false ), field_00d( false ), field_010( NULL ), field_d20( 1 ), field_d40( 0 ),
	  field_e14( false ), field_e15( false ), field_e16( false ), field_e17( false ), field_e18( 0 ),
	  field_e1c( false ), field_e1d( false ), field_e24( false ), field_e25( false ), field_e26( false ),
	  field_e28( 0.0f ), field_e2c( 0 )
{
	field_010 = new tMemberCallback<tState_SingleCampaignScreen,tServerManager::tServerInitInfo>( this, fn_0047d2ec );
}

}
