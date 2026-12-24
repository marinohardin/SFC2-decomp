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
