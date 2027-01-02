//	tState_Namespace_Race__tState_PersonalCampaignSetup.cpp: tState_Namespace_Race::tState_PersonalCampaignSetup.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/tValueBase.h"

// MATCH-ONLY: both constructors are inline in the original; unsorted/tValueBase.h declares them out
// of line for other units' sake. Only with both inline here does VC6 call tValueI<tString>'s
// constructor (0x0043d2ef) and tValueBase's (0x00436633) in this state's.
inline tNotifier::tNotifier()
{
}

inline tValueBase::tValueBase()
{
}

#include "unsorted/tState_PersonalCampaignSetup.h"

#include <map>

#include "Tiger/tcrandsequence.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/fn_004d26fb_map.h"
#include "unsorted/fn_004d2797_owner.h"
#include "unsorted/fn_004d27fa_owner.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_00571b81_vector.h"
#include "unsorted/fn_005e89fd_layout.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/fn_00c7c120_Object.h"
#include "unsorted/tObject_00479331.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tState_Tactical.h"
#include "unsorted/fn_00478db4_owner.h"

extern const char *g_00849744;	// "General_Error"
void fn_00460175();

// HYPOTHESIS: a pointer to the state's name string, like the one tState_CampaignSelector returns.
extern char *g_00849738;

// HYPOTHESIS: the state's table of control names, as the other states pass one to 0x004d31ed.
extern char g_00849690[];

// The object at 0x0090e008.
#include "unsorted/fn_0090e008_class.h"

// The clear of field_c0's tree.
#include "unsorted/fn_0047935a_tree.h"

#include "Common/Thread/AccessPointer.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_005f105c_owner.h"
#include "unsorted/fn_005f10f4_owner.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tClientCharacter.h"
#include "unsorted/tObject_0040ce21.h"

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_00478000.cpp does.
template<> inline tAccessPointer<fn_0042a480_object, tSingleAccessWrapper<fn_0042a480_object> >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

class tCharacterLogOnCtlrC;
extern tCharacterLogOnCtlrC *g_0090e00c;
extern bool g_0090e010;

// HYPOTHESIS: the names of a state and of the panel that asks whether to leave, and the text shown
// while the log-on goes on; their contents are not recovered.
extern const char *g_00849730;
extern const char *g_00849734;
extern const char *g_00849748;

class fn_006071ba_Object;
fn_006071ba_Object *fn_00607150();
void fn_006071c8();
int fn_005d4753();
char fn_0046a713();


namespace tState_Namespace_Race
{

void fn_00478485();

// MATCH-ONLY: one library vector in the original; its copy constructor (0x00571b81) and its
// destructor (0x00571a7a) are claimed under two types.
struct fn_00477c6e_list : public fn_00571b81_vector
{
	fn_00477c6e_list( const fn_00571b81_vector &x ) : fn_00571b81_vector( x ) {}
	~fn_00477c6e_list() { ( (fn_005717f7_vector *)this )->~fn_005717f7_vector(); }
};

// HYPOTHESIS: a global tMatrix at 0x00910cd0; its name is not known.
// FUNCTION: STARFLEETOP 0x00477a4a
// FUNCTION: STARFLEETOP 0x00477a5b
tMatrix g_00910cd0;

// FUNCTION: STARFLEETOP 0x00477a6d
tState_PersonalCampaignSetup::tState_PersonalCampaignSetup()
	: field_1c( false ), field_1d( false ), field_bc( 0 ), field_138( false ), field_13c( 0 ),
	  field_140( false ), field_141( false ), field_154( "" ), field_17c( false )
{
}

// FUNCTION: STARFLEETOP 0x00477b79
// FUNCTION: STARFLEETOP 0x00477b95
tState_PersonalCampaignSetup::~tState_PersonalCampaignSetup()
{
}

// FUNCTION: STARFLEETOP 0x00477c6e
bool tState_PersonalCampaignSetup::vfunction2()
{
	field_1c = false;
	field_1d = false;
	field_138 = false;
	field_140 = false;
	field_141 = false;
	field_17c = false;

	( (fn_004d2797_owner *)&field_d4 )->fn_004d2797( 0x10006, "ErrorOk", 0 );
	( (fn_004d2797_owner *)&field_d4 )->fn_004d2797( 0x10007, "ExitYesNo", 0 );
	( (fn_004d27fa_owner *)&field_d4 )->fn_004d27fa( "ErrorMessage" );
	( (fn_004d27fa_owner *)&field_d4 )->fn_004d27fa( "BigYesNoMessage" );
	( (fn_004d2797_owner *)&field_d4 )->fn_004d2797( 0x10004, "Password", 0 );
	( (fn_004d2797_owner *)&field_d4 )->fn_004d2797( 0x10005, "ExitPassword", 0 );
	( (fn_004d26fb_map *)&field_d4 )->fn_004d26fb( (int)&field_60, "CDKey" );
	fn_00478375();

	( (tCRandomSequence *)g_0090be9c )->mSetSeed( (int32u)g_00c7c120.mGetTick() );
	g_00898c24->vfunction9( "arrow" );

	( (fn_0047935a_tree *)&field_c0 )->clear();
	if ( g_0090e008 != 0 && ( (fn_005e89fd_layout *)g_0090e008 )->fn_005e8f25() != 0 )
	{
		// HYPOTHESIS: the object 0x005e8f25 returns holds a list of four-byte values at +0xa8.
		fn_00477c6e_list list( *(const fn_00571b81_vector *)( ( (fn_005e89fd_layout *)g_0090e008 )->fn_005e8f25() + 0xa8 ) );
		for ( long **it = list.first; it != list.last; ++it )
			*( (tObject_00479331 *)&field_c0 )->fn_00479331( (char *)it ) = *(int *)it;
	}

	fn_004785e4( gObject_0092deb4->vfunction39() );
	fn_00478559( 0 );
	fn_004d31ed( vfunction13(), 1, g_00849690, 640, 480 );
	tString version( gObject_0090b730.fn_0060ca77() );
	fn_004d3179( "VersionString", version );
	return true;
}

// Runs the state: field_13c is the step of the log-on it is in.
// MATCH-ONLY: 0x005d4753, 0x006071c8 and 0x00460175 read no `this` and are claimed as free
// functions, but the original passes an object in ecx; it tests only al of the first one's result.
// The cast to tAccessPointer<int, int> names the folded operator* (0x00604259) by its one symbol.
// FUNCTION: STARFLEETOP 0x00477e40
void tState_PersonalCampaignSetup::vfunction3()
{
	c_0046aa10_message msg;
	int step = 0;

	switch (field_13c)
	{
	case 0:
		while (fn_0046aa10( &msg ))
		{
			if (field_1c)
			{
				switch (msg.id)
				{
				case 0x10002:
					{
						( (fn_00478db4_owner *)this )->fn_00478db4();
						static tObject_0040ce21 marker( "I gave up!" );
						fn_004d32c4( g_00849734 );
						fn_00469e0c( "Upsell" );
						return;
					}
				case 0x10003:
					field_1c = false;
					fn_004d32c4( g_00849734 );
					break;
				}
			}
			else if (field_138)
			{
				if (msg.id == 0x10006)
				{
					fn_00479234();
					if (field_140)
					{
						field_13c = 1;
						field_140 = false;
						fn_0047926b();
						return;
					}
				}
			}
			else
			{
				switch (msg.id)
				{
				case 0x10009:
					field_141 = false;
					fn_00478792();
					return;
				case 0x10000:
					( (fn_00478db4_owner *)this )->fn_00478db4();
					if (field_13c == 4)
						field_1d = true;
					else
						fn_0046a713();
					return;
				case 0x102:
					fn_004d31ed( g_00849734, 0, 0, 640, 480 );
					field_1c = true;
					break;
				case 0x10008:
					field_17c = true;
					fn_00469e0c( g_00849730 );
					break;
				case 0x1000c:
					step = 1;
					break;
				case 0x1000d:
					step = -1;
					break;
				}
			}
		}
		if (field_bc != field_a0.m18)
		{
			field_a0 = field_a0.m18 - 1;
			if (field_a0.m18 < 1)
				field_a0 = 18;
			step = 1;
		}
		if (step != 0)
			fn_00478559( step );
		break;

	case 1:
		while (fn_0046aa10( &msg ))
		{
			switch (msg.id)
			{
			case 0x10004:
				field_13c = 0;
				field_141 = true;
				fn_004792fa();
				fn_00478792();
				break;
			case 0x10005:
				field_13c = 0;
				fn_004792fa();
				field_60 = "";
				( (void (__fastcall *)( void * ))::fn_00460175 )( this );
				break;
			}
		}
		break;

	case 2:
		if (!( (fn_00478db4_owner *)this )->fn_00478507())
		{
			int code = ( (fn_005f105c_owner *)g_0090e00c )->fn_005f107f();
			if (code != 7)
			{
				field_13c = 0;
				( (fn_00478db4_owner *)this )->fn_00479149();
				switch (code)
				{
				case 1:
					if (field_141)
					{
						field_13c = 0;
						field_140 = true;
						( (fn_00478db4_owner *)this )->fn_00478a9e( 1 );
					}
					else
					{
						field_13c = 1;
						fn_0047926b();
					}
					break;
				case 8:
					field_13c = 3;
					( (fn_00478db4_owner *)this )->fn_00478ec6(
						( (fn_00478db4_owner *)this )->fn_00478e2a( g_00849748 ), field_178, true );
					break;
				default:
					( (fn_00478db4_owner *)this )->fn_00478a9e( code );
					break;
				}
			}
			else if (( (fn_00478db4_owner *)this )->fn_00478f66() == 0)
				( (fn_00478db4_owner *)this )->fn_00478a9e( 0 );
		}
		break;

	case 3:
		if (!( (fn_00478db4_owner *)this )->fn_00478507())
		{
			int code = ( (fn_005f105c_owner *)g_0090e00c )->fn_005f105c();
			if (code != 3)
			{
				field_13c = 0;
				( (fn_00478db4_owner *)this )->fn_00479149();
				if (code == 4)
				{
					field_17c = true;
					( (tClientCharacter &)*(tAccessPointer<int, int> &)gObject_0092deb4->fn_004d16b2() ).fn_0042984d(
						*(tClientCharacter *)( (fn_005f10f4_owner *)g_0090e00c )->fn_005f10f4() );
					g_0090e010 = true;
					( (void (__fastcall *)( void * ))::fn_006071c8 )( fn_00607150() );
				}
				else
					( (fn_00478db4_owner *)this )->fn_00478a9e( code );
			}
			else if (( (fn_00478db4_owner *)this )->fn_00478f66() == 0)
				( (fn_00478db4_owner *)this )->fn_00478a9e( 0 );
		}
		break;

	case 4:
		if (g_0090e008 == 0 || ( (bool (__fastcall *)( void * ))::fn_005d4753 )( g_0090e008 ))
		{
			field_13c = 0;
			if (g_0090e008 != 0)
			{
				delete g_0090e008;
				g_0090e008 = 0;
			}
			if (field_1d)
			{
				field_1d = false;
				fn_0046a713();
				return;
			}
			if (field_1c)
			{
				field_1c = false;
				fn_004d32c4( g_00849734 );
				fn_00469e0c( "Upsell" );
				return;
			}
		}
		break;
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00478300 _$E31

// MATCH-ONLY: 0x00478485 and 0x00460175 read no `this` and are claimed as free functions, but
// the original passes it in ecx, as to a member.
// FUNCTION: STARFLEETOP 0x00478301
bool tState_PersonalCampaignSetup::vfunction4()
{
	field_d4.fn_004d290d();
	( (void (__fastcall *)( void * ))fn_00478485 )( this );
	fn_00479234();
	( (fn_00478db4_owner *)this )->fn_00479149();
	fn_004d32c4( g_00849744 );
	fn_004d32c4( vfunction13() );
	if ( !field_17c )
	{
		( (void (__fastcall *)( void * ))::fn_00460175 )( this );
		( (fn_00478db4_owner *)this )->fn_00478db4();
	}
	return true;
}

// FUNCTION: STARFLEETOP 0x00478359
char *tState_PersonalCampaignSetup::vfunction13()
{
	return g_00849738;
}

}
