//	tState_Namespace_CampaignSelector__tState_CampaignSelector.cpp: tState_Namespace_CampaignSelector::tState_CampaignSelector.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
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

#include <utility>
#include <vector>
#include "Common/MemberCallback.h"
#include "Common/Thread/AccessPointer.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/fn_0045f3d2_owner.h"
#include "unsorted/fn_0045fe71_owner.h"
#include "unsorted/fn_004601db_class.h"
#include "unsorted/fn_0046062e_class.h"
#include "unsorted/fn_00461875_Element.h"
#include "unsorted/fn_005db2da_owner.h"
#include "unsorted/fn_005dc089_elem.h"
#include "unsorted/fn_005f105c_owner.h"
#include "unsorted/fn_005f10f4_owner.h"
#include "unsorted/fn_00606f87_owner.h"
#include "unsorted/fn_0090e008_class.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tCharacterLogOnCtlrC.h"
#include "unsorted/tClientCharacter.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tServerManager.h"

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_00478000.cpp does.
template<> inline tAccessPointer<fn_0042a480_object, tSingleAccessWrapper<fn_0042a480_object> >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

// MATCH-ONLY: the vector's destructor is claimed on fn_00460c1d_class (0x00460c1d).
template<> inline std::vector< fn_005dc089_elem >::~vector()
{
	((fn_00460c1d_class*)this)->~fn_00460c1d_class();
}

// The SDK's template bodies, which Common/Callback.h and Common/MemberCallback.h leave to the
// units that instantiate them.
template< typename tnResult >
inline tCallback<tnResult>::~tCallback()
{}

template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::~tMemberCallback()
{}

// Defined in unsorted/fn_00461000.cpp (0x004612f3, 0x00461319).
template< typename tParam, typename tClass >
tMemberCallback< tClass, tParam > CreateCallback( tClass* object, void (tClass::*func)( tParam result ) );
void fn_00461319( const std::pair< fn_00461875_Element*, fn_00461875_Element* >& range, const tMemberCallback< tState_Namespace_CampaignSelector::tState_CampaignSelector, const tServerListAquisition::tServerInfo& >& function );

// HYPOTHESIS: the two ends of the server list, made from the vector as fn_005f9a6d_range in
// unsorted/fn_005F9000.cpp is.
struct fn_0045e9a4_range : public std::pair< fn_00461875_Element*, fn_00461875_Element* >
{
	fn_0045e9a4_range( const std::vector< fn_005dc089_elem >& elements )
		: std::pair< fn_00461875_Element*, fn_00461875_Element* >( (fn_00461875_Element*)elements.begin(), (fn_00461875_Element*)elements.end() ) {}
};

extern tCharacterLogOnCtlrC *g_0090e00c;

// HYPOTHESIS: the names of the panel that asks whether to leave and of the state that follows, the
// name of a control, and the texts shown while the log-on goes on.
extern char *g_00844104;
extern char *g_00844114;
extern char *g_00844130;
extern char *g_00844138;
extern char *g_0084413c;
extern char *g_00844140;

class fn_006071ba_Object;
fn_006071ba_Object *fn_00607150();
void fn_006071c8();
int fn_005d4753();
char fn_0046a713();
void fn_00460175();
int __stdcall fn_004d269b( int a, int b, char c );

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








// HYPOTHESIS: a global tMatrix at 0x0090d268; its name is not known.
// FUNCTION: STARFLEETOP 0x0045e3e7
// FUNCTION: STARFLEETOP 0x0045e3f8
tMatrix g_0090d268;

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

}

// The SDK's inline tOptex destructor, as in unsorted/fn_00461000.cpp. The original sets no unwind
// state before calling it.
// MATCH-ONLY: the SDK declares no throw(); the build otherwise keeps the unwind state stores.
inline tOptex::~tOptex() throw()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections && fpSharedInfo != NULL)
			::DeleteCriticalSection(&fpSharedInfo->fCriticalSection);
		if (fEvent != NULL)
			::CloseHandle(fEvent);
		if (fFileMapping == NULL) {
			delete fpSharedInfo;
		} else {
			::UnmapViewOfFile(fpSharedInfo);
			::CloseHandle(fFileMapping);
		}
	}
}

namespace tState_Namespace_CampaignSelector
{

// Runs the state: m_a4 is the step of the log-on it is in.
// MATCH-ONLY: 0x005d4753, 0x006071c8, 0x00460175 and 0x004d269b read no `this` and are claimed as
// free functions, but the original passes an object in ecx; it tests only al of the first one's
// result. The cast to tAccessPointer<int, int> names the folded operator* (0x00604259) by its one
// symbol, and the others name the callees by the views they are claimed on.
// FUNCTION: STARFLEETOP 0x0045e9a4
void tState_CampaignSelector::vfunction3()
{
	c_0046aa10_message msg;

	switch (m_a4)
	{
	case 0:
		while (fn_0046aa10( &msg ))
		{
			if (m_0c)
			{
				switch (msg.id)
				{
				case 0x1000c:
					{
						reinterpret_cast<fn_0046018d_class *>( this )->fn_0046018d();
						static tObject_0040ce21 marker( "I gave up!" );
						fn_004d32c4( g_00844104 );
						fn_00469e0c( "Upsell" );
						return;
					}
				case 0x1000d:
					m_0c = false;
					fn_004d32c4( g_00844104 );
					break;
				}
			}
			else if (m_90)
			{
				if (msg.id == 0x1000e)
					reinterpret_cast<fn_004602b2_class *>( this )->fn_00460610();
			}
			else
			{
				switch (msg.id)
				{
				case 0x10002:
					fn_0045f500();
					return;
				case 0x10001:
					fn_0045fd54();
					return;
				case 0x10000:
					reinterpret_cast<fn_0046018d_class *>( this )->fn_0046018d();
					if (m_a4 == 6)
						m_0d = true;
					else
						fn_0046a713();
					return;
				case 0x202:
					reinterpret_cast<fn_0045f3d2_owner *>( this )->fn_0045f3d2( (tListBox_Select *)msg.m_04 );
					break;
				case 0x102:
					fn_004d31ed( g_00844104, 0, 0, 640, 480 );
					m_0c = true;
					break;
				}
			}
		}
		break;

	case 1:
		{
			bool refresh = false;
			if (!m_a8 && !reinterpret_cast<fn_005db2da_owner *>( m_e8 )->fn_005db2da())
				m_a8 = true;
			// MATCH-ONLY: the original expands the library's size(), begin() and end(), which
			// fn_00460b73_class lacks or declares out of line; the erase has its claim's name.
			std::vector<fn_0045e63a_record> &records = reinterpret_cast<std::vector<fn_0045e63a_record> &>( m_ec );
			if (records.size() < m_e8->fn_005db1d5().size())
			{
				reinterpret_cast<fn_00460b73_class &>( records ).erase( records.begin(), records.end() );
				fn_00461319( fn_0045e9a4_range( m_e8->fn_005db1d5() ), CreateCallback( this,
					reinterpret_cast<void (tState_CampaignSelector::*)( const tServerListAquisition::tServerInfo& )>( &fn_0046062e_class::fn_0046062e ) ) );
				refresh = true;
			}
			if (m_a8)
			{
				union { int ( __stdcall *plain )( int, int, char ); int ( fn_004d2636_object::*member )( int, int, char ); } enable;
				enable.plain = ::fn_004d269b;
				m_a4 = 0;
				refresh = true;
				( m_2c.*enable.member )( (int)g_00844118, (int)g_00844130, true );
			}
			if (refresh)
				fn_0045f571();
		}
		break;

	case 2:
		m_a4 = 3;
		reinterpret_cast<fn_004602b2_class *>( this )->fn_004602b2(
			reinterpret_cast<fn_004601db_class *>( this )->fn_00460216( g_00844138 ), m_e0, true );
		break;

	case 3:
		if (!fn_0045f400())
		{
			if (( (tServerManager *)g_0090e008 )->fn_005d449a() && ( (tServerManager *)g_0090e008 )->fn_005d4488())
			{
				m_a4 = 4;
				reinterpret_cast<fn_004602b2_class *>( this )->fn_004602b2(
					reinterpret_cast<fn_004601db_class *>( this )->fn_00460216( g_0084413c ), m_e0, true );
				reinterpret_cast<fn_0045fe71_owner *>( this )->fn_0045fe71();
			}
			else if (reinterpret_cast<fn_004602b2_class *>( this )->fn_0046034f() == 0)
				fn_0045fecc( 0 );
		}
		return;

	case 4:
		if (!fn_0045f400())
		{
			switch (( (tBaseWeapon *)m_100 )->tBaseWeapon::vfunction144())
			{
			case 0:
				if (reinterpret_cast<fn_004602b2_class *>( this )->fn_0046034f() == 0)
					fn_0045fecc( 0 );
				return;
			case 1:
				m_a4 = 5;
				reinterpret_cast<fn_004602b2_class *>( this )->fn_0046052c();
				reinterpret_cast<fn_004602b2_class *>( this )->fn_004602b2(
					reinterpret_cast<fn_004601db_class *>( this )->fn_00460216( g_00844140 ), m_e0, true );
				if (g_0090e00c == 0)
					g_0090e00c = new tCharacterLogOnCtlrC;
				{
					std::string empty( "" );
					g_0090e00c->fn_005f0f42(
						( (fn_0042a480_object &)*(tAccessPointer<int, int> &)gObject_0092deb4->fn_004d16b2() ).FUN_0042a99a(),
						( (fn_0042a480_object &)*(tAccessPointer<int, int> &)gObject_0092deb4->fn_004d16b2() ).FUN_0042aa0b(),
						empty,
						( (fn_0042a480_object &)*(tAccessPointer<int, int> &)gObject_0092deb4->fn_004d16b2() ).FUN_0042a92f(), 60.0 );
				}
				break;
			case 2:
				m_a4 = 0;
				reinterpret_cast<fn_004602b2_class *>( this )->fn_0046052c();
				reinterpret_cast<fn_004602b2_class *>( this )->fn_00460539(
					reinterpret_cast<fn_00606f87_owner *>( m_100 )->fn_00606f4b().c_str(), std::string( "" ) );
				reinterpret_cast<fn_0046018d_class *>( this )->fn_0046018d();
				break;
			}
		}
		break;

	case 5:
		if (!fn_0045f400())
		{
			int code = ( (fn_005f105c_owner *)g_0090e00c )->fn_005f105c();
			if (code != 3)
			{
				m_a4 = 0;
				reinterpret_cast<fn_004602b2_class *>( this )->fn_0046052c();
				if (code == 4)
				{
					m_e4 = true;
					( (tClientCharacter &)*(tAccessPointer<int, int> &)gObject_0092deb4->fn_004d16b2() ).fn_0042984d(
						*(tClientCharacter *)( (fn_005f10f4_owner *)g_0090e00c )->fn_005f10f4() );
					( (void (__fastcall *)( void * ))::fn_006071c8 )( fn_00607150() );
				}
				else
				{
					( (void (__fastcall *)( void * ))::fn_00460175 )( this );
					if (code != 5)
						fn_0045fecc( code );
					else
					{
						m_e4 = true;
						fn_00469e0c( g_00844114 );
					}
				}
			}
			else if (reinterpret_cast<fn_004602b2_class *>( this )->fn_0046034f() == 0)
				fn_0045fecc( 0 );
		}
		return;

	case 6:
		if (g_0090e008 == 0 || ( (bool (__fastcall *)( void * ))::fn_005d4753 )( g_0090e008 ))
		{
			m_a4 = 0;
			if (g_0090e008 != 0)
			{
				delete g_0090e008;
				g_0090e008 = 0;
			}
			if (m_0d)
			{
				m_0d = false;
				fn_0046a713();
				return;
			}
			if (m_0c)
			{
				m_0c = false;
				fn_004d32c4( g_00844104 );
				fn_00469e0c( "Upsell" );
				return;
			}
		}
		break;
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0045f1e3 _$E32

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
