//	tState_Namespace_CampaignSelector__tState_CampaignSelector.cpp: tState_Namespace_CampaignSelector::tState_CampaignSelector.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tState_CampaignSelector.h"
#include "unsorted/c_00468677_source.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_0046018d_class.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/fn_004602b2_class.h"
#include "unsorted/fn_004d2797_owner.h"
#include "unsorted/fn_004d27fa_owner.h"
#include "unsorted/fn_0060b3f4_Object.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/fn_00c7c120_Object.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tServerListAquisition.h"
// The mouse at 0x00898c24.
#include "unsorted/tState_Tactical.h"

// HYPOTHESIS: the pointer at 0x00844118, which points at the string "CampaignSelector".
extern char *g_00844118;

// HYPOTHESIS: the tables handed on with the state's screen and with the one 0x008440f0 names
// ("CampaignList"), and the names of two controls.
extern char *g_00844088[];
extern char *g_008440a0[];
extern char *g_008440f0;
extern char *g_00844124;
extern char *g_0084412c;

// HYPOTHESIS: a flag cleared when the state starts.
extern bool g_0090e010;

bool fn_004d31b2( long arg1, long arg2 );

// Defined in unsorted/fn_0045F000.cpp (0x0045f368) and fn_004D3143.cpp; no header declares them.
void fn_0045f368();
void fn_004d3306( long arg1 );

#include "unsorted/fn_005d5643_object.h"
#include "unsorted/fn_0042511e_tree.h"
#include "unsorted/fn_005fb14e_tree.h"

// Defined in unsorted/tVerification.cpp (0x0055fd14).
template<> void fn_0055dd78_tree::_Init();

// MATCH-ONLY: the three library maps' default constructors, which the constructor below expands:
// an allocator and a comparison byte, the multi flag at +0xc, then the tree's set-up by the name
// its claim has. The library's _Init is protected, so the first and third reach it from a class
// derived from the tree.
struct fn_0045e574_tree : fn_0055dd78_tree
{
	void fn_init() { _Init(); }
};

inline fn_00460acb_base::fn_00460acb_base(const fn_004d2636_less& pred, const fn_004d2636_allocator& al)
	: m_0x00( al ), m_0x01( pred ), m_0x0c( false )
{
	( (fn_0045e574_tree*)this )->fn_init();
}

inline fn_00460b03_part::fn_00460b03_part(const fn_004d2636_less& pred, const fn_004d2636_allocator& al)
	: m_0x00( al ), m_0x01( pred ), m_0x0c( false )
{
	( (fn_0042511e_tree*)this )->fn_0042511e();
}

inline fn_00460b3b_part::fn_00460b3b_part(const fn_004d2636_less& pred, const fn_004d2636_allocator& al)
	: m_0x00( al ), m_0x01( pred ), m_0x0c( false )
{
	( (fn_0045e574_tree*)this )->fn_init();
}








namespace tState_Namespace_CampaignSelector
{

// FUNCTION: STARFLEETOP 0x0045e40a
tState_CampaignSelector::tState_CampaignSelector() :
	m_0c( false ),
	m_0d( false ),
	m_10( 0 ),
	m_14( 0 ),
	m_90( false ),
	m_a4( 0 ),
	m_a8( false ),
	m_ac( "" ),
	m_bc( "" ),
	m_d0( 0 ),
	m_d8( 0 ),
	m_e0( 120 ),
	m_e4( false ),
	m_e8( 0 ),
	m_ec( 0, fn_0045e63a_record(), std::allocator<fn_0045e63a_record>() ),
	m_fc( 0 ),
	m_100( 0 )
{
}

}

// FUNCTION: STARFLEETOP 0x0045e574
fn_004d2636_object::fn_004d2636_object() :
	fn_00460acb_base(),
	m_0x14(),
	m_0x28(),
	m_0x3c(),
	m_0x54()
{
}

// FUNCTION: STARFLEETOP 0x0045e5f7
fn_0045e63a_record::fn_0045e63a_record() :
	m_168(),
	m_178()
{
}

// The record's implicit destructor, which the constructor's temporary above makes this unit emit.
// FUNCTION: STARFLEETOP 0x0045e63a ??1fn_0045e63a_record@@UAE@XZ

namespace tState_Namespace_CampaignSelector
{

// FUNCTION: STARFLEETOP 0x0045e558
// FUNCTION: STARFLEETOP 0x0045e681
tState_CampaignSelector::~tState_CampaignSelector()
{
}

// The casts name 0x0046018d, 0x004d2797 and 0x004d27fa by their claims, which are written on
// views of this state and of its member at +0x2c.
// FUNCTION: STARFLEETOP 0x0045e70f
bool tState_CampaignSelector::vfunction2()
{
	m_0c = false;
	m_0d = false;
	m_90 = false;
	m_a4 = 0;
	m_ac = "";
	m_bc = "";
	m_e4 = false;
	m_e8 = new fn_005daf4f_object;
	reinterpret_cast<fn_0046018d_class *>( this )->fn_0046018d();
	fn_0045f500();
	reinterpret_cast<fn_004d2797_owner &>( m_2c ).fn_004d2797( 0x1000e, "ErrorOk", 0 );
	reinterpret_cast<fn_004d2797_owner &>( m_2c ).fn_004d2797( 0x1000f, "ExitYesNo", 0 );
	reinterpret_cast<fn_004d2797_owner &>( m_2c ).fn_004d2797( 0x10001, g_00844124, 0 );
	reinterpret_cast<fn_004d2797_owner &>( m_2c ).fn_004d2797( 0x10002, g_0084412c, 0 );
	reinterpret_cast<fn_004d27fa_owner &>( m_2c ).fn_004d27fa( "ErrorMessage" );
	reinterpret_cast<fn_004d27fa_owner &>( m_2c ).fn_004d27fa( "BigYesNoMessage" );
	fn_0045f264();
	g_0090e010 = false;
	g_0090be9c->vfunction3( (long)g_00c7c120.mGetTick() );
	g_00898c24->vfunction9( "arrow" );
	fn_004d31ed( vfunction13(), 1, g_00844088, 640, 480 );
	fn_004d31b2( (long)g_008440f0, (long)g_008440a0 );
	tString version( gObject_0090b730.fn_0060ca77() );
	fn_004d3179( "VersionString", version );
	m_18 = -1;
	m_10 = fn_004d3446( 0x10005 );
	m_14 = fn_004d3446( 0x10006 );
	if (m_10)
		m_10->vfunction67( 1, 0 );
	if (m_14)
		m_14->vfunction67( 1, 0 );
	fn_0060b3f4()->fn_0060b47b();
	if (( *gObject_0092deb4->fn_004d16b2() ).FUN_0042a92f().empty())
		( *gObject_0092deb4->fn_004d16b2() ).FUN_0042a480();
	if (fn_005d5643()->fn_005d5c03() == 0)
		fn_0045f571();
	return true;
}

// The casts name 0x0045f368, 0x00460610, 0x0046052c and 0x0046018d by their claims; 0x0045f368 is
// called with this state in ecx.
// FUNCTION: STARFLEETOP 0x0045f1e4
bool tState_CampaignSelector::vfunction4()
{
	delete m_e8;
	m_e8 = 0;
	m_2c.fn_004d290d();
	// MATCH-ONLY: 0x0045f368 is claimed as a free function; the cast passes this.
	((void (__fastcall *)(tState_CampaignSelector *))&fn_0045f368)(this);
	reinterpret_cast<fn_004602b2_class *>( this )->fn_00460610();
	reinterpret_cast<fn_004602b2_class *>( this )->fn_0046052c();
	fn_004d3306( (long)g_008440f0 );
	fn_004d32c4( vfunction13() );
	m_a4 = 0;
	if (!m_e4)
		reinterpret_cast<fn_0046018d_class *>( this )->fn_0046018d();
	return true;
}

// FUNCTION: STARFLEETOP 0x0045f25e
char *tState_CampaignSelector::vfunction13()
{
	return g_00844118;
}

}
