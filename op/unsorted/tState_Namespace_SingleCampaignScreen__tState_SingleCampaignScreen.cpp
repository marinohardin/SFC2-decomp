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
#include "Common/Thread/AccessPointer.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_0047d517_owner.h"
#include "unsorted/fn_0047dd24_owner.h"
#include "unsorted/fn_005f105c_owner.h"
#include "unsorted/fn_005f10f4_owner.h"
#include "unsorted/fn_005f1114_owner.h"
#include "unsorted/fn_0090e008_class.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tCharacterLogOnCtlrC.h"
#include "unsorted/tClientCharacter.h"
#include "unsorted/tServerManager.h"
#include "unsorted/tWinClock.h"

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_00478000.cpp does.
template<> inline tAccessPointer<fn_0042a480_object, tSingleAccessWrapper<fn_0042a480_object> >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

bool fn_004d31b2( long arg1, long arg2 );

// HYPOTHESIS: the pointer at 0x0084a0c4 is the name "SingleCampaignMapList"; 0x00849fe8 is a global
// whose address is passed on, its type not known.
extern const char *g_0084a0c4;
extern char g_00849fe8[];
// HYPOTHESIS: the pointer at 0x0084a0f0 is this state's name, returned as the other states do.
extern char *g_0084a0f0;
extern const char *g_0084a0f8;
void fn_004d3306( long arg1 );

// HYPOTHESIS: the names of three states, of a panel 0x004d3306 takes, of two radios, and of the
// panel that asks whether to leave; then the texts shown with the time the two steps of the log-on
// have left.
extern const char *g_0084a0cc;
extern const char *g_0084a0d0;
extern const char *g_0084a0d4;
extern const char *g_0084a0d8;
extern const char *g_0084a0dc;
extern const char *g_0084a0e0;
extern const char *g_0084a0e4;
extern const char *g_0084a0fc;
extern const char *g_0084a100;

extern tCharacterLogOnCtlrC *g_0090e00c;
extern bool g_0090e010;

class fn_006071ba_Object;
fn_006071ba_Object *fn_00607150();
void fn_006071c8();
void fn_0047dca6();
int fn_005d4753();
char fn_0046a713();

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

// Runs the state: steps the pictures while the campaign loads, waits for the server to stop or
// start, follows the log-on, then handles the panel's messages.
// MATCH-ONLY: 0x005d4753, 0x0047dca6 and 0x006071c8 read no `this` and are claimed as free
// functions, but the original passes an object in ecx; it tests only al of the first one's result.
// The cast to tAccessPointer<int, int> names the folded operator* (0x00604259) by its one symbol.
// FUNCTION: STARFLEETOP 0x0047c4fb
void tState_SingleCampaignScreen::vfunction3()
{
	c_0046aa10_message msg;

	if (field_e1c)
	{
		while (fn_0046aa10( &msg ))
		{
			if (msg.id == 2)
			{
				if (field_d20 == 4 && field_e25)
					((fn_0047d517_owner *)this)->fn_0047d517();
				else
					fn_0047d23d( field_d20 + 1 );
			}
		}
		if (field_e25)
		{
			tWinClock clock;
			if (clock.GetCurrentSystemTime() - field_e18 > 60000)
			{
				if (field_d20 == 4)
					((fn_0047d517_owner *)this)->fn_0047d517();
				else
					fn_0047d23d( field_d20 + 1 );
			}
		}
		return;
	}

	if (field_e26 && g_0090e008 != 0)
	{
		if (( (bool (__fastcall *)( void * ))::fn_005d4753 )( g_0090e008 ))
		{
			field_e26 = false;
			delete g_0090e008;
			g_0090e008 = 0;
			if (field_00d)
			{
				field_00d = false;
				fn_0046a713();
			}
			else if (field_00c)
			{
				field_00c = false;
				fn_004d32c4( g_0084a0e4 );
				fn_00469e0c( "Upsell" );
			}
		}
		return;
	}

	if (field_e25 && ( (tServerManager *)g_0090e008 )->fn_005d449a())
	{
		field_e25 = false;
		field_e15 = true;
		if (g_0090e00c == 0)
			g_0090e00c = new tCharacterLogOnCtlrC;
		g_0090e00c->fn_005f0fcf(
			( (fn_0042a480_object &)*(tAccessPointer<int, int> &)gObject_0092deb4->fn_004d16b2() ).FUN_0042a99a(),
			( (fn_0042a480_object &)*(tAccessPointer<int, int> &)gObject_0092deb4->fn_004d16b2() ).FUN_0042aa0b(),
			"",
			( (fn_0042a480_object &)*(tAccessPointer<int, int> &)gObject_0092deb4->fn_004d16b2() ).FUN_0042aa2b(),
			600.0 );
	}

	if (field_e15)
	{
		int code = ( (fn_005f105c_owner *)g_0090e00c )->fn_005f107f();
		if (code != 7)
		{
			( (void (__fastcall *)( void * ))::fn_0047dca6 )( this );
			field_e15 = false;
			if (code == 8)
			{
				field_e16 = true;
				( (fn_005f1114_owner *)g_0090e00c )->fn_005f1114( 600.0 );
				field_e20 = 600;
			}
			else
				( (fn_0047dd24_owner *)this )->fn_0047dac2( code );
		}
		else
		{
			double left = g_0090e00c->fn_005f10a2();
			if (left == 0.0)
			{
				( (void (__fastcall *)( void * ))::fn_0047dca6 )( this );
				field_e15 = false;
				( (fn_0047dd24_owner *)this )->fn_0047dac2( 0 );
			}
			else
			{
				if ((int)left != field_e20)
				{
					( (fn_0047dd24_owner *)this )->fn_0047dbbe( g_0084a100, field_e20 );
					field_e20 = (int)left;
				}
			}
		}
	}

	if (field_e16)
	{
		int code = ( (fn_005f105c_owner *)g_0090e00c )->fn_005f105c();
		if (code != 3)
		{
			( (void (__fastcall *)( void * ))::fn_0047dca6 )( this );
			field_e16 = false;
			field_e24 = true;
			if (code == 4)
			{
				( (tClientCharacter &)*(tAccessPointer<int, int> &)gObject_0092deb4->fn_004d16b2() ).fn_0042984d(
					*(tClientCharacter *)( (fn_005f10f4_owner *)g_0090e00c )->fn_005f10f4() );
				g_0090e010 = true;
				( (void (__fastcall *)( void * ))::fn_006071c8 )( fn_00607150() );
			}
			else
			{
				if (g_0090e00c != 0)
				{
					delete g_0090e00c;
					g_0090e00c = 0;
				}
				( (fn_0047dd24_owner *)this )->fn_0047dac2( code );
			}
		}
		else
		{
			double left = g_0090e00c->fn_005f10a2();
			if (left == 0.0)
			{
				( (void (__fastcall *)( void * ))::fn_0047dca6 )( this );
				field_e16 = false;
				( (fn_0047dd24_owner *)this )->fn_0047dac2( 0 );
			}
			else
			{
				if ((int)left != field_e20)
				{
					( (fn_0047dd24_owner *)this )->fn_0047dbbe( g_0084a0fc, field_e20 );
					field_e20 = (int)left;
				}
			}
		}
	}

	if (!field_e15 && !field_e16)
	{
		while (fn_0046aa10( &msg ))
		{
			if (field_00c)
			{
				switch (msg.id)
				{
				case 0x10011:
					((fn_0047db81_owner *)this)->fn_0047db81();
					fn_004d32c4( g_0084a0e4 );
					fn_00469e0c( "Upsell" );
					return;
				case 0x1000e:
					field_00c = false;
					fn_004d32c4( g_0084a0e4 );
					break;
				}
			}
			else if (field_e14)
			{
				if (msg.id == 0x1000f)
					( (fn_0047dd24_owner *)this )->fn_0047dd24();
			}
			else
			{
				switch (msg.id)
				{
				case 0x10000:
					fn_00469e0c( g_0084a0d0 );
					return;
				case 0x104:
					((fn_0047db81_owner *)this)->fn_0047db81();
					if (field_e26)
						field_00d = true;
					else
						fn_0046a713();
					return;
				case 0x10003:
					gObject_0092deb4->vfunction6( 0 );
					fn_00469e0c( g_0084a0d4 );
					return;
				case 0x10002:
					fn_00469e0c( g_0084a0cc );
					return;
				case 0x10001:
					fn_00469e0c( "HotKeys" );
					break;
				case 0x202:
					fn_0047cf6d();
					break;
				case 0x102:
					if (!field_e1d)
					{
						field_00c = true;
						fn_004d31ed( g_0084a0e4, 0, 0, 640, 480 );
					}
					break;
				case 0x1000a:
					((fn_0047da92_owner *)this)->fn_0047da92( fn_004d3551( (long)vfunction13(), (long)g_0084a0e0 ) - 1 );
					break;
				case 0x10009:
					((fn_0047da92_owner *)this)->fn_0047da61( fn_004d3551( (long)vfunction13(), (long)g_0084a0dc ) - 1 );
					break;
				case 0x10007:
					fn_004d3306( (long)g_0084a0d8 );
					// falls through
				case 0x10008:
					fn_0047d5a6();
					break;
				}
			}
		}
	}

	if (field_d40 != field_d24.m18)
	{
		field_d24 = field_d24.m18 - 1;
		if (field_d24.m18 < 1)
			field_d24 = 18;
		((fn_0047d982_owner *)this)->fn_0047d982( 1 );
	}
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
