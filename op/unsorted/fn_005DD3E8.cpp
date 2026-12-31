// Unit:      unsorted/fn_005DD3E8.cpp
// Functions: 0x005dd3e8 to 0x005ddf18, 27 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include "unsorted/fn_004cf594_class.h"
#include "unsorted/fn_0060a54d_class.h"
#include "unsorted/c_00546027.h"
#include "unsorted/tMetaMapControl.h"
#include "unsorted/tMetaClientNewsCtlrC.h"
#include "unsorted/tNewsStory.h"
#include "unsorted/fn_00571a58_owner.h"
#include "unsorted/fn_0053440f_object.h"
#include "unsorted/fn_005de28c_Vector.h"
#include "unsorted/tShadowBase.h"
#include "unsorted/tCurrentTime.h"
#include "unsorted/c_004bdd0d_Object.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/nAsyncClientNewsProcedures__tInitialize.h"
#include "Source/MetaClient/MetaClientNews/MetaClientNewsPanel.h"
#include "Common/MemberCallback.h"
#include <algorithm>
#include "unsorted/tShip.h"
#include "unsorted/tListBox_News.h"
#include "unsorted/c_00c690d0_Object.h"
#include "unsorted/fn_005de0cf_Pred.h"
#include "unsorted/fn_005de1b8_Pred.h"
#include "unsorted/fn_005de222_Pred.h"

// Defined in unsorted/fn_00425000.cpp (0x0042500f).
template<> std::vector< tString >::iterator std::vector< tString >::erase( iterator first, iterator last );

// The specializations are defined in unsorted/fn_005DE000.cpp.
namespace std {
template<>
void _Sort_0( tNewsStory** _F, tNewsStory** _L, fn_005de0cf_Pred _P, tNewsStory** );
template<>
void _Sort_0( tNewsStory** _F, tNewsStory** _L, fn_005de1b8_Pred _P, tNewsStory** );
template<>
void _Sort_0( tNewsStory** _F, tNewsStory** _L, fn_005de222_Pred _P, tNewsStory** );
}

// HYPOTHESIS: looks up what a name identifies (0x00675ec0 follows tCastMgr's constructor).
int fn_00675ec0( const tString &name );
extern c_00c690d0_Object *g_p00c690d0;
long __fastcall fn_005c7fb3(char* param_1);
long __fastcall fn_005c7fb7(tCurrentTime* param_1);
long __fastcall fn_005e8efa( void* self );
void fn_005de667( tNewsStory** range[2], const tMemberCallback< tMetaClientNewsCtlrC, tNewsStory* >& callback );
void fn_005de6cc( tMetaClientNewsCtlrC::tMenuItem::eType* range[2], const tMemberCallback< tMetaClientNewsCtlrC, tMetaClientNewsCtlrC::tMenuItem::eType >& callback );
void fn_005de731( tMetaClientNewsCtlrC::tMenuItem** range[2], const tMemberCallback< tMetaClientNewsCtlrC, tMetaClientNewsCtlrC::tMenuItem* >& callback );

// The SDK's template bodies, which Common/Callback.h and Common/MemberCallback.h leave to the
// units that instantiate them.
template< typename tnResult >
inline tCallback<tnResult>::~tCallback()
{}

template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::~tMemberCallback<tnMemberClass,tnResult>()
{}

template< typename tParam, typename tClass >
tMemberCallback< tClass, tParam > CreateCallback( tClass* object, void (tClass::*func)( tParam result ) );

// The specializations are defined in unsorted/fn_005DE000.cpp.
template<>
tMemberCallback< tMetaClientNewsCtlrC, tNewsStory* > CreateCallback( tMetaClientNewsCtlrC* object, void (tMetaClientNewsCtlrC::*func)( tNewsStory* result ) );
template<>
tMemberCallback< tMetaClientNewsCtlrC, tMetaClientNewsCtlrC::tMenuItem::eType > CreateCallback( tMetaClientNewsCtlrC* object, void (tMetaClientNewsCtlrC::*func)( tMetaClientNewsCtlrC::tMenuItem::eType result ) );
template<>
tMemberCallback< tMetaClientNewsCtlrC, tMetaClientNewsCtlrC::tMenuItem* > CreateCallback( tMetaClientNewsCtlrC* object, void (tMetaClientNewsCtlrC::*func)( tMetaClientNewsCtlrC::tMenuItem* result ) );

extern char g_00c38458;    // "ASCIICharacterSet"
// The strings are defined in unsorted/fn_005DCB96.cpp.
#include "unsorted/g_00c38980_Owner.h"
#include "unsorted/g_00c38990_Owner.h"
#include "unsorted/g_00c389a0_Owner.h"
#include "unsorted/g_00c389b0_Owner.h"

extern std::string g_00c389c0;
extern std::string g_00c389d0;
extern std::string g_00c389e0;
extern std::string g_00c389f0;
extern std::string g_00c38a08;
extern std::string g_00c38a18;
extern std::string g_00c38a28;
extern std::string g_00c38a38;
extern std::string g_00c38a48;
extern std::string g_00c38a58;
extern std::string g_00c38a68;
extern std::string g_00c38a78;
extern std::string g_00c38a90;

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
extern int g_0091f8b8;

// HYPOTHESIS: the class is unnamed; its one known member is a string at +0x8.
class fn_005dd986_owner
{
public:
	~fn_005dd986_owner();

	char m_00[8];
	std::string m_08;
};

// HYPOTHESIS: the class of 0x005dda1c and 0x005dda37 is unnamed.
class fn_005dda1c_owner
{
public:
	void fn_005dda1c();
	void fn_005dda37(int param_1);
};

// MATCH-ONLY: tMenuItem's vftable (0x007b4cc8) has one slot, the label method (0x005ddfb4,
// overridden by 0x005de014), but tMenuItem declares that method non-virtual, as it is claimed, and
// a virtual destructor in its place. 0x005dda37 calls the slot through this view of the item.
class fn_005dda37_item
{
public:
	virtual std::string vfunction1();
};

class fn_005ddcb5_owner
{
public:
	int fn_005ddcb5();
};

// MATCH-ONLY: inline in the SDK, as in unsorted/tMetaClientNewsCtlrC.cpp.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// MATCH-ONLY: inline in the SDK; Optex.h declares it only. Its out-of-line copy (0x004297fa) is
// claimed in unsorted/tClientCharacter.cpp. The original sets no unwind state before the guard's
// release, so the compiler knew Leave cannot throw; here that takes the throw().
inline void tOptex::Leave() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections )
		{
			::LeaveCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		else if( --fpSharedInfo->fRecurseCount > 0 )
		{
			::InterlockedDecrement( &fpSharedInfo->fLockCount );
		}
		else
		{
			fpSharedInfo->fThreadId = 0;
			if( ::InterlockedDecrement( &fpSharedInfo->fLockCount ) > 0 )
			{
				::SetEvent( fEvent );
			}
		}
	}
}

// MATCH-ONLY: builds the pair 0x005de667 takes while the callback's temporary is alive.
inline void fn_005de667_range( fn_005717f7_vector& stories, const tMemberCallback< tMetaClientNewsCtlrC, tNewsStory* >& callback )
{
	tNewsStory** range[2] = { (tNewsStory**)stories.m_first, (tNewsStory**)stories.m_last };
	fn_005de667( range, callback );
}

// HYPOTHESIS: the pair of pointers 0x005de6cc and 0x005de731 take, built as a temporary argument;
// its name is not known.
template< typename tElement >
struct fn_005de6cc_range
{
	fn_005de6cc_range( tElement* first, tElement* last )
	{
		m_range[0] = first;
		m_range[1] = last;
	}

	tElement* m_range[2];
};

// MATCH-ONLY: the vector's push_back, reached through the folded copy claimed at 0x00571a69.
inline void fn_00571a69_push( fn_005717f7_vector& items, tMetaClientNewsCtlrC::tMenuItem* const& item )
{
	((fn_00571a58_owner*)&items)->fn_00571a69( (int)&item );
}

// FUNCTION: STARFLEETOP 0x005dd3e8
void tMetaClientNewsCtlrC::fn_005dd3e8( const tNewsStory& story )
{
	tOptex::tGuard guard( &fOptex );

	tNewsStory* copy = new tNewsStory( story );
	// MATCH-ONLY: push_back is reached through the folded copy claimed at 0x00571a69.
	((fn_00571a58_owner*)&fMenuItems)->fn_00571a69( (int)&copy );
}

// FUNCTION: STARFLEETOP 0x005dd45c
void tMetaClientNewsCtlrC::fn_005dd45c( fn_005717f7_vector& stories )
{
	tOptex::tGuard guard( &fOptex );

	for (void** i = stories.m_first; i != stories.m_last; ++i)
		delete (tNewsStory*)*i;
	((fn_0053440f_object*)&stories)->fn_005ff7ac();
}

// HYPOTHESIS: the vector at +0x3c, declared as fMenuItems, holds the stories not yet added.
// FUNCTION: STARFLEETOP 0x005dd4bb
bool tMetaClientNewsCtlrC::fn_005dd4bb()
{
	tOptex::tGuard guard( &fOptex );

	// MATCH-ONLY: the library vector that the fn_005717f7_vector member stands for, for its size().
	std::vector< tNewsStory* >& pending = *(std::vector< tNewsStory* >*)&fMenuItems;
	if (pending.size() > 0)
	{
		((fn_005de28c_Vector*)&fStories)->fn_005de28c( (tNewsStory**)fStories.m_last,
			(tNewsStory* const*)fMenuItems.m_first, (tNewsStory* const*)fMenuItems.m_last );
		((fn_0053440f_object*)&pending)->fn_005ff7ac();
		fn_005dd538();
		return true;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x005dd538
void tMetaClientNewsCtlrC::fn_005dd538()
{
	tOptex::tGuard guard( &fOptex );

	g_004bd805_Object.fn_004bdd67();
	fn_005de667_range( fStories, CreateCallback( this, &tMetaClientNewsCtlrC::fn_005dddf4 ) );
}

// FUNCTION: STARFLEETOP 0x005dd5a9
void fn_005dd5a9_class::fn_005dd5a9()
{
	// MATCH-ONLY: the caller's placeholder stands for the news controller.
	tMetaClientNewsCtlrC* ctlr = (tMetaClientNewsCtlrC*)this;
	tOptex::tGuard guard( &ctlr->fOptex );

	ctlr->fn_005dd45c( ctlr->fStories );
	((tMetaClientNewsPanel*)ctlr->fRelay)->fn_005df230();
}

// FUNCTION: STARFLEETOP 0x005dd5f6
const std::string& fn_005dd5f6()
{
	return g_00c38458 ? g_00c389c0 : g_00c38a48;
}

// FUNCTION: STARFLEETOP 0x005dd60a
const std::string& fn_005dd60a()
{
	return g_00c38458 ? g_00c389b0_Owner::g_00c389b0 : g_00c38a38;
}

// HYPOTHESIS: 0x0055e60f is one folded body, claimed on another class; its result is not used here.
// The labels are strings passed by reference (see tMenuItem's constructor).
// FUNCTION: STARFLEETOP 0x005dd61e
void tMetaClientNewsCtlrC::fn_005dd61e()
{
	((c_00427db2*)fn_00607d61())->fn_0055e60f();
	if (g_00c38458)
	{
		fn_00571a69_push( fSubscriptions, new tMenuItem( (tMenuItem::eType)0, (const char*)&g_00c389f0 ) );
		fn_00571a69_push( fSubscriptions, new tMenuItem( (tMenuItem::eType)0, (const char*)&g_00c389e0 ) );
		fn_00571a69_push( fSubscriptions, new tMenuItem( (tMenuItem::eType)0, (const char*)&g_00c389d0 ) );
	}
	else
	{
		fn_00571a69_push( fSubscriptions, new tMenuItem( (tMenuItem::eType)0, (const char*)&g_00c38a78 ) );
		fn_00571a69_push( fSubscriptions, new tMenuItem( (tMenuItem::eType)0, (const char*)&g_00c38a68 ) );
		fn_00571a69_push( fSubscriptions, new tMenuItem( (tMenuItem::eType)0, (const char*)&g_00c38a58 ) );
	}
	if (g_00c38458)
	{
		fn_00571a69_push( fSubscriptions, new tSubscription( (tMenuItem::eType)1, (void*)0, (const char*)&g_00c389a0_Owner::g_00c389a0, (void*)0 ) );
		fn_00571a69_push( fSubscriptions, new tSubscription( (tMenuItem::eType)1, (void*)0, (const char*)&g_00c38990_Owner::g_00c38990, (void*)2 ) );
		fn_00571a69_push( fSubscriptions, new tSubscription( (tMenuItem::eType)1, (void*)0, (const char*)&g_00c38980_Owner::g_00c38980, (void*)1 ) );
	}
	else
	{
		fn_00571a69_push( fSubscriptions, new tSubscription( (tMenuItem::eType)1, (void*)0, (const char*)&g_00c38a28, (void*)0 ) );
		fn_00571a69_push( fSubscriptions, new tSubscription( (tMenuItem::eType)1, (void*)0, (const char*)&g_00c38a18, (void*)2 ) );
		fn_00571a69_push( fSubscriptions, new tSubscription( (tMenuItem::eType)1, (void*)0, (const char*)&g_00c38a08, (void*)1 ) );
	}
	fn_005dd991();
	// MATCH-ONLY: 0x005dda1c is declared on an unnamed class.
	((fn_005dda1c_owner*)this)->fn_005dda1c();
}

// FUNCTION: STARFLEETOP 0x005dd92c
void tMetaClientNewsCtlrC::fn_005dd92c()
{
	for (void** i = fSubscriptions.m_first; i != fSubscriptions.m_last; ++i)
		delete (fn_005dd986_owner*)*i;
	fn_005e30ac_images( fSubscriptions ).clear();
	fn_00607d61()->dc_ClearDropLists();
	((tMetaMapNormalHex*)fn_00607d61())->fn_005e488e();
	fn_005dddd1();
}

// FUNCTION: STARFLEETOP 0x005dd986
fn_005dd986_owner::~fn_005dd986_owner()
{
}

// FUNCTION: STARFLEETOP 0x005dd991
void tMetaClientNewsCtlrC::fn_005dd991()
{
	// MATCH-ONLY: the library vectors that the fn_005717f7_vector members stand for, for their
	// begin() and end().
	std::vector< tMenuItem::eType >& types = *(std::vector< tMenuItem::eType >*)&fMenuTypes;
	std::vector< tMenuItem* >& items = *(std::vector< tMenuItem* >*)&fSubscriptions;

	fn_005de6cc( fn_005de6cc_range< tMenuItem::eType >( types.begin(), types.end() ).m_range,
		CreateCallback( this, &tMetaClientNewsCtlrC::fn_005ddef3 ) );
	fn_005de731( fn_005de6cc_range< tMenuItem* >( items.begin(), items.end() ).m_range,
		CreateCallback( this, &tMetaClientNewsCtlrC::fn_005dde77 ) );
	fn_005dddd1();
}

// HYPOTHESIS: the symbol table gives 0x005e488e to tMetaMapNormalHex, though the object here is
// the one 0x00607d61 returns (identical code folded); the int at +0x18 of the result is unnamed.
// FUNCTION: STARFLEETOP 0x005dda1c
void fn_005dda1c_owner::fn_005dda1c()
{
	fn_005dda37(*(const int*)((const char*)&((tMetaMapNormalHex*)fn_00607d61())->fn_005e488e() + 0x18));
}

// FUNCTION: STARFLEETOP 0x005dda37
void fn_005dda1c_owner::fn_005dda37(int param_1)
{
	// MATCH-ONLY: the placeholder stands for the news controller.
	tMetaClientNewsCtlrC* ctlr = (tMetaClientNewsCtlrC*)this;
	std::string label = ((fn_005dda37_item*)ctlr->fSubscriptions.m_first[param_1])->vfunction1();

	if (g_00c38458)
	{
		if (label == g_00c389f0)
			std::sort( (tNewsStory**)ctlr->fStories.m_first, (tNewsStory**)ctlr->fStories.m_last, fn_005de0cf_Pred() );
		else if (label == g_00c389e0)
			std::sort( (tNewsStory**)ctlr->fStories.m_first, (tNewsStory**)ctlr->fStories.m_last, fn_005de1b8_Pred() );
		else if (label == g_00c389d0)
			std::sort( (tNewsStory**)ctlr->fStories.m_first, (tNewsStory**)ctlr->fStories.m_last, fn_005de222_Pred() );
	}
	else
	{
		if (label == g_00c38a78)
			std::sort( (tNewsStory**)ctlr->fStories.m_first, (tNewsStory**)ctlr->fStories.m_last, fn_005de0cf_Pred() );
		else if (label == g_00c38a68)
			std::sort( (tNewsStory**)ctlr->fStories.m_first, (tNewsStory**)ctlr->fStories.m_last, fn_005de1b8_Pred() );
		else if (label == g_00c38a58)
			std::sort( (tNewsStory**)ctlr->fStories.m_first, (tNewsStory**)ctlr->fStories.m_last, fn_005de222_Pred() );
	}
	ctlr->fn_005dd538();
}

// FUNCTION: STARFLEETOP 0x005ddb4f
void tMetaClientNewsCtlrC::fn_005ddb4f( int param_1 )
{
	tSubscription* subscription = dynamic_cast< tSubscription* >( (tMenuItem*)fSubscriptions.m_first[param_1 + 3] );
	switch (fn_005c7fb3( (char*)subscription ))
	{
	case 1:
		((tObject_0090b730*)subscription)->fn_0060ca94( 0 );
		fn_005dd991();
		break;
	case 0:
		((tObject_0090b730*)subscription)->fn_0060ca94( 1 );
		fn_005dd991();
		break;
	}
	fn_005dd538();
	fn_005ddc0c();
}

// FUNCTION: STARFLEETOP 0x005ddbac
bool tMetaClientNewsCtlrC::fn_005ddbac( tNewsStory* story )
{
	for (void** i = fSubscriptions.m_first; i != fSubscriptions.m_last; ++i)
	{
		tSubscription* subscription = dynamic_cast< tSubscription* >( (tMenuItem*)*i );
		if (subscription && fn_005c7fb7( (tCurrentTime*)subscription ) == story->fn_0054744c())
			return fn_005c7fb3( (char*)subscription ) ? false : true;
	}
	return false;
}

// HYPOTHESIS: scrolls the news list box to its last 19 items.
// FUNCTION: STARFLEETOP 0x005ddc0c
void tMetaClientNewsCtlrC::fn_005ddc0c()
{
	int id = fn_00675ec0( tString( g_00c38a90.c_str() ) );
	if (id)
	{
		tListBox_News_Session* list = dynamic_cast< tListBox_News_Session* >( g_p00c690d0 ? g_p00c690d0->fn_00674750( id ) : 0 );
		// MATCH-ONLY: 0x005ddcb5 is claimed on an unnamed class.
		if (list)
			list->vfunction47( ((fn_005ddcb5_owner*)this)->fn_005ddcb5() - 19 < 0 ? 0 : ((fn_005ddcb5_owner*)this)->fn_005ddcb5() - 19 );
	}
}

// FUNCTION: STARFLEETOP 0x005ddcb5
int fn_005ddcb5_owner::fn_005ddcb5()
{
	return g_0091f8b8;
}

// HYPOTHESIS: the four functions below act on three objects 0x2c apart at the address 0x005e488e
// returns (identical code folded, as at 0x005dda1c). The caller of the first three (0x005df3bc)
// passes the news controller, and an argument they do not read.
// FUNCTION: STARFLEETOP 0x005ddcbb
void tMetaClientNewsCtlrC::fn_005ddcbb( long* param_1 )
{
	char* views = (char*)&((tMetaMapNormalHex*)fn_00607d61())->fn_005e488e();
	((fn_004cf594_class*)(views + 0x2c))->fn_004c2288();
	((fn_004cf594_class*)(views + 0x58))->fn_004c2288();
}

// FUNCTION: STARFLEETOP 0x005ddcde
void tMetaClientNewsCtlrC::fn_005ddcde( long* param_1 )
{
	char* views = (char*)&((tMetaMapNormalHex*)fn_00607d61())->fn_005e488e();
	((tValueIntStat*)views)->fn_004cf594( param_1[1] );
	((fn_004cf594_class*)(views + 0x2c))->fn_004c2288();
	((fn_004cf594_class*)(views + 0x58))->fn_004c2288();
	// MATCH-ONLY: 0x005dda37 is declared on the unnamed class of 0x005dda1c.
	((fn_005dda1c_owner*)this)->fn_005dda37( *(const int*)(views + 0x18) );
}

// FUNCTION: STARFLEETOP 0x005ddd1d
void tMetaClientNewsCtlrC::fn_005ddd1d( long* param_1 )
{
	char* views = (char*)&((tMetaMapNormalHex*)fn_00607d61())->fn_005e488e();
	((fn_004cf594_class*)views)->fn_004c2288();
	((fn_004cf594_class*)(views + 0x58))->fn_004c2288();
}

// FUNCTION: STARFLEETOP 0x005ddd3f
void tMetaClientNewsCtlrC::fn_005ddd3f( long* param_1 )
{
	char* views = (char*)&((tMetaMapNormalHex*)fn_00607d61())->fn_005e488e();
	((fn_004cf594_class*)views)->fn_004c2288();
	((tValueIntStat*)(views + 0x2c))->fn_004cf594( param_1[1] );
	((fn_004cf594_class*)(views + 0x58))->fn_004c2288();
	fn_005ddb4f( *(const int*)(views + 0x44) );
}

// FUNCTION: STARFLEETOP 0x005ddd7e
void tMetaClientNewsCtlrC::fn_005ddd7e( long* param_1 )
{
	char* views = (char*)&((tMetaMapNormalHex*)fn_00607d61())->fn_005e488e();
	((fn_004cf594_class*)views)->fn_004c2288();
	((fn_004cf594_class*)(views + 0x2c))->fn_004c2288();
}

// FUNCTION: STARFLEETOP 0x005ddda0
void tMetaClientNewsCtlrC::fn_005ddda0( long* param_1 )
{
	char* views = (char*)&((tMetaMapNormalHex*)fn_00607d61())->fn_005e488e();
	((fn_004cf594_class*)views)->fn_004c2288();
	((fn_004cf594_class*)(views + 0x2c))->fn_004c2288();
	((tValueIntStat*)(views + 0x58))->fn_004cf594( param_1[1] );
}

// FUNCTION: STARFLEETOP 0x005dddd1
void tMetaClientNewsCtlrC::fn_005dddd1()
{
	char* views = (char*)&((tMetaMapNormalHex*)fn_00607d61())->fn_005e488e();
	for (int i = 0; i < 3; i++)
	{
		((fn_004cf594_class*)(views + i * 0x2c))->fn_004c2288();
	}
}

// FUNCTION: STARFLEETOP 0x005dddf4
void tMetaClientNewsCtlrC::fn_005dddf4( tNewsStory* story )
{
	if (fn_005ddbac( story ))
	{
		tString text( ((const std::string*)story->fn_00547450( g_00c38458 != 0 ))->c_str() );
		// MATCH-ONLY: the getter of the story's dword is the folded copy claimed on tShip.
		g_004bd805_Object.fn_004bd8d4( &text, fn_005ddf18( ((const tShip*)story)->fn_005462cc() ) );
	}
}

// HYPOTHESIS: the object 0x0055e60f returns is an array of string lists, one per menu item type.
// FUNCTION: STARFLEETOP 0x005dde77
void tMetaClientNewsCtlrC::fn_005dde77( tMenuItem* item )
{
	std::vector<tString>* lists = (std::vector<tString>*)((c_00427db2*)fn_00607d61())->fn_0055e60f();
	// MATCH-ONLY: the label is the vftable's one slot, and the item's type is read through the
	// folded getter at 0x005e8efa.
	lists[ fn_005e8efa( item ) ].push_back( ((fn_005dda37_item*)item)->vfunction1() );
}

// HYPOTHESIS: empties the labels of one menu item type, in the array 0x005dde77 adds to.
// FUNCTION: STARFLEETOP 0x005ddef3
void tMetaClientNewsCtlrC::fn_005ddef3( tMenuItem::eType type )
{
	std::vector<tString>* lists = (std::vector<tString>*)((c_00427db2*)fn_00607d61())->fn_0055e60f();
	lists[ type ].clear();
}

// HYPOTHESIS: the color 0x005ddf18 takes, as bit fields; its type's own name is not known.
struct fn_005ddf18_color
{
	unsigned int red : 8;
	unsigned int green : 8;
	unsigned int blue : 8;
	unsigned int unused : 8;
};

// HYPOTHESIS: a 0x00BBGGRR color to 5 bits each, red on top.
// FUNCTION: STARFLEETOP 0x005ddf18
int tMetaClientNewsCtlrC::fn_005ddf18( long param_1 )
{
	tOptex::tGuard guard( &fOptex );
	const fn_005ddf18_color& color = *(const fn_005ddf18_color*)&param_1;
	return (short)(((short)(color.green * 0x1fu / 0xff) | ((short)(color.red * 0x1fu / 0xff) << 5)) << 5) |
		(short)(color.blue * 0x1fu / 0xff);
}
