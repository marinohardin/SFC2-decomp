//	tState_Namespace_Setup::tState_SelectGame.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tGameState.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tObject_0092deb4.h"
class tObject; template<> inline std::vector< tObject* >::iterator std::vector< tObject* >::erase( iterator _F, iterator _L );
namespace tState_Namespace_Setup
{

// HYPOTHESIS: derived from tGameState like the other states. Only the slots needed here are declared.
class tState_SelectGame : public tGameState
{
public:
	tState_SelectGame();
	virtual bool vfunction2();
	virtual void vfunction3();
	virtual bool vfunction4();
	virtual char *vfunction13();

	// HYPOTHESIS: field_0d is set while the exit dialog is up; the meaning of field_0c is not known.
	bool field_0c;
	bool field_0d;
	// This state's name, as vfunction13 returns it.
	const char *field_10;
	// HYPOTHESIS: the member follows the destructor at 0x0047b8bc.
	fn_005717f7_vector field_14;
};

}

// A pointer to the state name "GameBrowser".
extern const char *g_00849d8c;
// HYPOTHESIS: the pointer at 0x00849d94 is this state's name, returned as the other states do.
extern char *g_00849d94;
// HYPOTHESIS: twelve pairs of control names, then the screen's descriptor.
extern const char *g_00849da0[12][2];
extern char g_00849e00[];
extern int gValue_0090bf1c;
extern char g_0096ecf8[];

class tObject;
void fn_0060c41e();

char __fastcall fn_00529741(char *data);
char __fastcall fn_0052974e(char *data);

namespace tState_Namespace_Setup
{

// FUNCTION: STARFLEETOP 0x0047b857
tState_SelectGame::tState_SelectGame()
{
	fn_0060c41e();
}

// FUNCTION: STARFLEETOP 0x0047b8a0 ??_GtState_SelectGame@tState_Namespace_Setup@@UAEPAXI@Z

// The implicit destructor.
// FUNCTION: STARFLEETOP 0x0047b8bc ??1tState_SelectGame@tState_Namespace_Setup@@UAE@XZ

// MATCH-ONLY: exists only to make this unit emit the implicit destructor claimed above; not a
// function of the original.
void fn_0047b8bc_emit( tState_SelectGame* state )
{
	state->tState_SelectGame::~tState_SelectGame();
}

// FUNCTION: STARFLEETOP 0x0047b8f1
char *tState_SelectGame::vfunction13()
{
	return g_00849d94;
}

// FUNCTION: STARFLEETOP 0x0047b8f7
bool tState_SelectGame::vfunction2()
{
	field_0d = false;
	for (int i = 0; i < 12; i++)
		fn_004d35e3( g_00849da0[i][0], g_00849da0[i][1], 0 );
	field_10 = vfunction13();
	fn_004d31ed( vfunction13(), 1, g_00849e00, 640, 480 );
	gValue_0090bf1c = 0;
	fn_004d3564( vfunction13(), "UITypeRadio", gObject_0092deb4->vfunction27() + 1 );
	field_0c = false;
	if (fn_00529741( g_0096ecf8 ))
	{
		if (!fn_0052974e( g_0096ecf8 ))
		{
			c_0046aa10_message msg;
			msg.id = 0x10003;
			fn_0046aa2b( &msg );
		}
		else
		{
			c_0046aa10_message msg;
			msg.id = 0x10004;
			fn_0046aa2b( &msg );
		}
	}
	g_0084b47c->vfunction21( 0x1c );
	gObject_0092deb4->vfunction114( 0 );
	return true;
}

// HYPOTHESIS: differs only in register choice: the original keeps this in esi and the walking
// pointer in edi, the rebuilt code the other way round.
// FUNCTION: STARFLEETOP 0x0047b9f4
bool tState_SelectGame::vfunction4()
{
	for (int i = 0; i < 12; i++)
		fn_004d35fa( g_00849da0[i][1] );
	fn_004d32c4( vfunction13() );
	// The vector's two erase bodies are folded with those of other pointer vectors.
	while (!reinterpret_cast<std::vector<void*> &>( field_14 ).empty())
	{
		fn_004d32c4( (const char *)reinterpret_cast<std::vector<void*> &>( field_14 ).back() );
		reinterpret_cast<std::vector<void*> &>( field_14 ).pop_back();
	}
	reinterpret_cast<std::vector<tObject*> &>( field_14 ).clear();
	return true;
}

// FUNCTION: STARFLEETOP 0x0047ba63
void tState_SelectGame::vfunction3()
{
	c_0046aa10_message msg;

	if (gNetControl.fn_00433e51())
	{
		if (gNetControl.fn_004317bd() & 8)
			fn_00469e0c( "CustomizeMultiplayer" );
		else
			fn_00469e0c( g_00849d8c );
		return;
	}
	if (gNetControl.fn_00434568())
	{
		fn_00469e0c( "GameConnections" );
		return;
	}
	while (fn_0046aa10( &msg ))
	{
		if (field_0d)
		{
			switch (msg.id)
			{
			case 0x10008:
				{
					static tObject_0040ce21 marker("I gave up!");
					fn_004d32c4( "CC_A3_ExitGame" );
					fn_00469e0c( "Upsell" );
					return;
				}
			case 0x10009:
				field_0d = false;
				fn_004d32c4( "CC_A3_ExitGame" );
				break;
			}
		}
		else
		{
			switch (msg.id)
			{
			case 0x10002:
				gObject_0092deb4->vfunction6( 4 );
				fn_00469e0c( "CS_setup" );
				return;
			case 0x10001:
				gObject_0092deb4->vfunction6( 0 );
				fn_00469e0c( "campaign" );
				return;
			case 0x10000:
				fn_00469e0c( "Credits" );
				return;
			case 0x102:
				fn_004d31ed( "CC_A3_ExitGame", 0, 0, 640, 480 );
				field_0d = true;
				break;
			case 0x10007:
				gObject_0092deb4->vfunction6( 0 );
				fn_00469e0c( "FilmRoom" );
				return;
			case 0x10006:
				fn_00469e0c( "VesselLibrary" );
				break;
			case 0x10005:
				fn_00469e0c( "HotKeys" );
				break;
			case 0x10003:
				gObject_0092deb4->vfunction6( 0 );
				fn_00469e0c( "GameConnections" );
				return;
			case 0x10004:
				gObject_0092deb4->vfunction6( 0 );
				fn_00469e0c( "GameConnections" );
				return;
			}
		}
	}
}

}
