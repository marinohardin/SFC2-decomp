//	tState_Namespace_Race__tState_PersonalCampaignSetup.cpp: tState_Namespace_Race::tState_PersonalCampaignSetup.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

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

// HYPOTHESIS: the object at 0x0090e008; other units keep their own view of it in a .cpp.
class fn_0090e008_class;
extern fn_0090e008_class *g_0090e008;

// The clear of field_c0's tree.
#include "unsorted/fn_0047935a_tree.h"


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
