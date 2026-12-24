// Unit:      unsorted/tState_Namespace_Setup__tState_Setup.cpp
// Functions: 0x0047bc96 to 0x0047c155, 10 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tGameState.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_00571a58_owner.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tObject_0092deb4.h"

// Pointers to the state names "SingleCampaignSelector" and "SelectGame".
extern const char *g_00849e98;
extern const char *g_00849e9c;
// HYPOTHESIS: sixteen pairs of control names, then the screen's descriptor.
extern const char *g_00849ea0[16][2];
extern char g_00849f20[];
extern int gValue_0090bf1c;
extern char g_0096ecf8[];

char __fastcall fn_00529741(char *data);
char __fastcall fn_0052974e(char *data);
char fn_0046a713();
void fn_0047c021();

// HYPOTHESIS: tState_Namespace_Setup is a namespace, and the state derives from tGameState as
// the other states do; only the members the unit's claimed functions need are declared.
namespace tState_Namespace_Setup { class tState_Setup : public tGameState
{
public:
	// No constructor or destructor declared: the original's destructor (0x0047c120) stores no
	// vtable of this class, as only VC6's implicit one does.
	virtual bool vfunction2();	// slot 1
	virtual void vfunction3();	// slot 2
	virtual char *vfunction13();	// slot 12
	// HYPOTHESIS: a member of this state (it takes this in ecx); the symbol table gives it no class.
	bool fn_0047c08a();

	// HYPOTHESIS: m_0d is set while the exit dialog is up; the meaning of m_0c is not known.
	bool m_0c;
	bool m_0d;
	const char *m_10;
	// HYPOTHESIS: a vector of pointers, destroyed through the folded 0x00571a7a.
	fn_005717f7_vector m_14;
};

}

// FUNCTION: STARFLEETOP 0x0047bc96
char *tState_Namespace_Setup::tState_Setup::vfunction13()
{
    return "CS_setup";
}

// The vector's push_back is the folded 0x00571a69, claimed on fn_00571a58_owner.
// FUNCTION: STARFLEETOP 0x0047bc9c
bool tState_Namespace_Setup::tState_Setup::vfunction2()
{
	m_0d = false;
	for (int i = 0; i < 16; i++)
		fn_004d35e3( g_00849ea0[i][0], g_00849ea0[i][1], 0 );
	((fn_00571a58_owner *)&m_14)->fn_00571a69( (int)&g_00849e9c );
	m_10 = vfunction13();
	fn_004d31ed( vfunction13(), 1, g_00849f20, 640, 480 );
	gValue_0090bf1c = 0;
	fn_004d3564( vfunction13(), "UITypeRadio", gObject_0092deb4->vfunction27() + 1 );
	m_0c = false;
	if (fn_00529741( g_0096ecf8 ) && !fn_0052974e( g_0096ecf8 ))
	{
		c_0046aa10_message msg;
		msg.id = 0x10006;
		fn_0046aa2b( &msg );
	}
	return true;
}

// FUNCTION: STARFLEETOP 0x0047bdde
void tState_Namespace_Setup::tState_Setup::vfunction3()
{
	c_0046aa10_message msg;

	while (fn_0046aa10( &msg ))
	{
		if (m_0d)
		{
			switch (msg.id)
			{
			case 0x1000c:
				{
					static tObject_0040ce21 marker("I gave up!");
					fn_004d32c4( "CC_A3_ExitGame" );
					fn_00469e0c( "Upsell" );
					return;
				}
			case 0x1000d:
				m_0d = false;
				fn_004d32c4( "CC_A3_ExitGame" );
				break;
			}
		}
		else
		{
			switch (msg.id)
			{
			case 0x10004:
				gObject_0092deb4->vfunction6( 4 );
				fn_00469e0c( "skirmish" );
				return;
			case 0x10002:
				gObject_0092deb4->vfunction6( 2 );
				fn_00469e0c( "TutorialSelector" );
				return;
			case 0x10001:
				fn_00469e0c( "Credits" );
				return;
			case 0x104:
				if (!fn_0047c08a())
				{
					fn_0046a713();
					return;
				}
				break;
			case 0x102:
				fn_004d31ed( "CC_A3_ExitGame", 0, 0, 640, 480 );
				m_0d = true;
				break;
			case 0x10005:
				gObject_0092deb4->vfunction6( 0 );
				// falls through
			case 0x10000:
				fn_0047c021();
				return;
			case 0x1000b:
				gObject_0092deb4->vfunction6( 0 );
				fn_00469e0c( "FilmRoom" );
				return;
			case 0x10009:
				fn_00469e0c( "HotKeys" );
				break;
			case 0x1000a:
				fn_00469e0c( "VesselLibrary" );
				break;
			case 0x10008:
				{
					int type = fn_004d3551( (long)vfunction13(), (long)"UITypeRadio" ) - 1;
					gObject_0092deb4->vfunction26( type );
					break;
				}
			case 0x10007:
				{
					gObject_0092deb4->vfunction6( 5 );
					fn_00469e0c( "netsetup" );
					static tObject_0040ce21 marker("that's fight!");
					return;
				}
			case 0x10006:
				gObject_0092deb4->vfunction6( 0 );
				fn_00469e0c( g_00849e98 );
				return;
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x0047c100
tState_Namespace_Setup::tState_Setup g_009132a8;

// The implicit destructor. Its scalar deleting destructor (0x0047c17b) belongs to another unit.
// FUNCTION: STARFLEETOP 0x0047c120 ??1tState_Setup@tState_Namespace_Setup@@UAE@XZ

// HYPOTHESIS: the implicit constructor too; it lies among the functions VC6 emits after the
// global's initializer, not in source order.
// FUNCTION: STARFLEETOP 0x0047c155 ??0tState_Setup@tState_Namespace_Setup@@QAE@XZ
