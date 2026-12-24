// Unit:      unsorted/fn_005DD3E8.cpp
// Functions: 0x005dd3e8 to 0x005ddf18, 27 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include "unsorted/fn_004cf594_class.h"
#include "unsorted/fn_0060a54d_class.h"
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

long __fastcall fn_005c7fb3(char* param_1);
long __fastcall fn_005c7fb7(tCurrentTime* param_1);
void fn_005dddd1();
void fn_005de667( tNewsStory** range[2], const tMemberCallback< tMetaClientNewsCtlrC, tNewsStory* >& callback );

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

// The specialization is defined in unsorted/fn_005DE000.cpp.
template<>
tMemberCallback< tMetaClientNewsCtlrC, tNewsStory* > CreateCallback( tMetaClientNewsCtlrC* object, void (tMetaClientNewsCtlrC::*func)( tNewsStory* result ) );

extern char g_00c38458;    // "ASCIICharacterSet"
// The strings are defined in unsorted/fn_005DD000.cpp and unsorted/fn_005DCB96.cpp.
extern std::string g_00c389b0;
extern std::string g_00c389c0;
extern std::string g_00c38a38;
extern std::string g_00c38a48;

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
	return g_00c38458 ? g_00c389b0 : g_00c38a38;
}

// HYPOTHESIS: the original calls 0x005dddd1 and returns; this build ends in a jump to it.
// FUNCTION: STARFLEETOP 0x005dd92c
void tMetaClientNewsCtlrC::fn_005dd92c()
{
	for (void** i = fSubscriptions.m_first; i != fSubscriptions.m_last; ++i)
		delete (fn_005dd986_owner*)*i;
	fn_005e30ac_images( fSubscriptions ).clear();
	fn_00607d61()->fn_0060a672();
	((tMetaMapNormalHex*)fn_00607d61())->fn_005e488e();
	// MATCH-ONLY: the original passes this to 0x005dddd1, which is claimed as a free function.
	((void (__fastcall*)( tMetaClientNewsCtlrC* ))fn_005dddd1)( this );
}

// FUNCTION: STARFLEETOP 0x005dd986
fn_005dd986_owner::~fn_005dd986_owner()
{
}

// HYPOTHESIS: the symbol table gives 0x005e488e to tMetaMapNormalHex, though the object here is
// the one 0x00607d61 returns (identical code folded); the int at +0x18 of the result is unnamed.
// FUNCTION: STARFLEETOP 0x005dda1c
void fn_005dda1c_owner::fn_005dda1c()
{
	fn_005dda37(*(const int*)((const char*)&((tMetaMapNormalHex*)fn_00607d61())->fn_005e488e() + 0x18));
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

// FUNCTION: STARFLEETOP 0x005ddd7e
void tMetaClientNewsCtlrC::fn_005ddd7e( long* param_1 )
{
	char* views = (char*)&((tMetaMapNormalHex*)fn_00607d61())->fn_005e488e();
	((fn_004cf594_class*)views)->fn_004c2288();
	((fn_004cf594_class*)(views + 0x2c))->fn_004c2288();
}

// FUNCTION: STARFLEETOP 0x005dddd1
void fn_005dddd1()
{
	char* views = (char*)&((tMetaMapNormalHex*)fn_00607d61())->fn_005e488e();
	for (int i = 0; i < 3; i++)
	{
		((fn_004cf594_class*)(views + i * 0x2c))->fn_004c2288();
	}
}
