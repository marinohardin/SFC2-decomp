//	tState_Namespace_SingleCampaignScreen::tState_SingleCampaignScreen.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tState_SingleCampaignScreen.h"
#include "unsorted/c_00468677_source.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/fn_004d2797_owner.h"
#include "unsorted/fn_004d27fa_owner.h"
#include "unsorted/fn_0047d982_owner.h"
#include "unsorted/fn_0047da92_owner.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/fn_0047db81_owner.h"
#include "unsorted/fn_0047d56b_owner.h"

bool fn_004d31b2( long arg1, long arg2 );

// HYPOTHESIS: the pointer at 0x0084a0c4 is the name "SingleCampaignMapList"; 0x00849fe8 is a global
// whose address is passed on, its type not known.
extern const char *g_0084a0c4;
extern char g_00849fe8[];
// HYPOTHESIS: the pointer at 0x0084a0f0 is this state's name, returned as the other states do.
extern char *g_0084a0f0;
extern const char *g_0084a0f8;
void fn_004d3306( long arg1 );

namespace tState_Namespace_SingleCampaignScreen
{

// FUNCTION: STARFLEETOP 0x0047c31a
// FUNCTION: STARFLEETOP 0x0047c336
tState_SingleCampaignScreen::~tState_SingleCampaignScreen()
{
	delete field_010;
}

// HYPOTHESIS: the functions at 0x004d2797 and 0x004d27fa work on the member at +0xdb0, those at
// 0x0047d982, 0x0047da61 and 0x0047da92 on this state; each is declared on a class of its own.
// FUNCTION: STARFLEETOP 0x0047c3ef
bool tState_SingleCampaignScreen::vfunction2()
{
	field_e1d = false;
	field_00c = false;
	field_00d = false;
	field_e14 = false;
	field_e15 = false;
	field_e16 = false;
	field_e24 = false;
	field_e25 = false;
	field_e26 = false;
	((fn_004d2797_owner *)&field_db0)->fn_004d2797( 0x1000f, "ErrorOk", 0 );
	((fn_004d27fa_owner *)&field_db0)->fn_004d27fa( "ErrorMessage" );
	((fn_004d27fa_owner *)&field_db0)->fn_004d27fa( "BigYesNoMessage" );
	fn_0047cc08();
	fn_004d31ed( vfunction13(), 1, g_00849fe8, 640, 480 );
	fn_004d31b2( (long)g_0084a0c4, (long)g_00849fe8 );
	field_d84 = fn_004d3446( 0x10005 );
	if (field_d84 != 0)
		field_d84->vfunction67( 1, 0 );
	field_d24 = gObject_0092deb4->vfunction39() + 1;
	((fn_0047d982_owner *)this)->fn_0047d982( 0 );
	((fn_0047da92_owner *)this)->fn_0047da61( 0 );
	((fn_0047da92_owner *)this)->fn_0047da92( 3 );
	fn_0047d17f();
	fn_0047cf6d();
	return true;
}

// FUNCTION: STARFLEETOP 0x0047cb87
bool tState_SingleCampaignScreen::vfunction4()
{
	field_db0.fn_004d290d();
	fn_0047cd54();
	fn_004d32c4( g_0084a0f8 );
	fn_004d3306( (long)g_0084a0c4 );
	fn_004d32c4( vfunction13() );
	if (field_e17)
	{
		char name[20];
		fn_0047d3cd( name );
		fn_004d32c4( name );
	}
	if (!field_e24)
		((fn_0047db81_owner *)this)->fn_0047db81();
	((fn_0047d56b_owner *)this)->fn_0047d56b();
	return true;
}

// FUNCTION: STARFLEETOP 0x0047cc02
char *tState_SingleCampaignScreen::vfunction13()
{
	return g_0084a0f0;
}

}
