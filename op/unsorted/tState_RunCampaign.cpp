#include "unsorted/tState_ContCampaign.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/fn_005ee1f6_owner.h"
#include "unsorted/tApplication.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/s_00844ed0_entry.h"

class tMatchedMission;
tMatchedMission *fn_005edc3b();
bool fn_0046a62d(char *name);
char fn_0046a713();
void fn_0052ea02();
void fn_004d3306( long arg1 );

// HYPOTHESIS: a step number; vfunction3 acts on 1 and 3 and reads no messages while it is set.
extern int g_00913234;
extern char *g_00849b0c;	// "SelectGame"

// HYPOTHESIS: the global state object of tState_RunCampaign, by analogy with the other
// tState getters; its one-line definition is not written yet.
extern tState_RunCampaign g_00911fc8;

// MATCH-ONLY: the compiler emits the implicit destructor only in a unit that uses it.
void fn_emit_00479bbe( tState_RunCampaign *state )
{
	state->tState_RunCampaign::~tState_RunCampaign();
}

// FUNCTION: STARFLEETOP 0x00479bbe ??1tState_RunCampaign@@UAE@XZ

// HYPOTHESIS: __stdcall and the void* return follow the other state getters (0x00473c34).
// FUNCTION: STARFLEETOP 0x00479c5a
void* __stdcall fn_00479c5a()
{
	return &g_00911fc8;
}

// FUNCTION: STARFLEETOP 0x00479c60
char *tState_RunCampaign::vfunction13()
{
	return "RunCampaign";
}

// HYPOTHESIS: the names of the state's controls, and of the value objects bound to them. The first
// loop's bound reaches into the second table.
extern s_00844ed0_entry g_00849a54[ 11 ];
extern const char *g_00849aa8[ 10 ];

// FUNCTION: STARFLEETOP 0x00479d45
void fn_00479d45()
{
	int i;
	for ( i = 0; i < 11; i++ )
		fn_004d35fa( g_00849a54[ i ].name );
	for ( i = 0; i < 10; i++ )
		delete fn_004d35bf( g_00849aa8[ i ], false );
	fn_004d35bf( "BriefingTextScene", false );
	fn_004d3306( (long)"MapIcons" );
}

// HYPOTHESIS: a member of this class, by the members it uses; adds text to the briefing shown.
// FUNCTION: STARFLEETOP 0x00479ef6
void tState_RunCampaign::fn_00479ef6( const std::string &aText )
{
	field_11e4 += aText;
	tString text( field_11e4.c_str() );
	field_11a4 = text;
}

// FUNCTION: STARFLEETOP 0x0047a4f5
void tState_RunCampaign::fn_0047a4f5()
{
	field_11fc = true;
	gNetControl.fn_00431917();
}

// FUNCTION: STARFLEETOP 0x0047a506
void tState_RunCampaign::fn_0047a506()
{
	field_11fd = true;
	fn_0047a6de();
}

// HYPOTHESIS: the object 0x005edc3b returns is the one 0x005ee289 is called on; how the two
// classes relate is not known.
// FUNCTION: STARFLEETOP 0x0047ab69
void tState_RunCampaign::vfunction3()
{
	c_0046aa10_message msg;

	fn_0047a6de();
	fn_0047a512();
	if (g_00913234 != 0)
	{
		if (g_00913234 == 3)
		{
			fn_00479da0();
			fn_004d34c5(0x10003, false);
			g_00913234 = 0;
		}
		if (g_00913234 == 1)
		{
			fn_0052ea02();
			field_1184 = reinterpret_cast<fn_005ee1f6_owner *>(fn_005edc3b())->fn_005ee289();
			field_1194 = true;
			g_00913234 = 3;
		}
		return;
	}

	while (fn_0046aa10(&msg))
	{
		if (field_119c)
		{
			switch (msg.id)
			{
			case 0x10006:
				fn_004d32c4("A3_CampaignQuit");
				field_119c = false;
				break;
			case 0x10007:
			case 0x10008:
				fn_004d32c4("A3_CampaignQuit");
				field_119c = false;
				fn_0046a62d(g_00849b0c);
				return;
			case 0x10009:
				field_119c = false;
				fn_004d32c4("A3_CampaignQuit");
				fn_0046a62d("Upsell");
				return;
			}
		}
		else
		{
			switch (msg.id)
			{
			case 0x102:
				if (vfunction13() != "RunCampaign")
					return;
				if (g_p008cc580->vfunction5("Debug", "DebugKeys", 0))
					return;
				fn_004d31ed("A3_CampaignQuit", 0, 0, 640, 480);
				field_119c = true;
				break;
			case 0x204:
			case 0x205:
			case 0x206:
				field_1184++;
				fn_0046a62d("RunCampaign");
				return;
			case 0x10003:
				if (field_1194)
					fn_0047b1ec();
				else
					fn_0046a713();
				return;
			}
		}
	}

	fn_0047ad51();
	if (gObject_0090b730.fn_0060ca4f() == 5 && !field_11fe)
		fn_0047a961();
}

// FUNCTION: STARFLEETOP 0x0047b249
void tState_RunCampaign::vfunction6( int param_1 )
{
	if (!field_1128)
		field_112c.fn_0046b995();
}
