// Unit:      unsorted/tSFCCallback_00430C76.cpp
// Functions: 0x00430c76 to 0x00430fe1, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include <windows.h>
#include <algorithm>
#include <vector>
#include "Common/Thread/Optex.h"
#include "unsorted/fn_00571a58_owner.h"
#include "unsorted/tSFCCallback.h"

extern "C" int atexit(void (*func)(void));

extern tOptex g_008fe8d8;

// MATCH-ONLY: the library vector's range erase, written out for 0x00430c76, 0x00430ccb and
// 0x00430d0d: the original expanded it, which /O1 leaves as a call for std::vector<void*>.
struct fn_00430c76_vector : public fn_005717f7_vector
{
	__forceinline void** begin() { return m_first; }
	__forceinline void** end() { return m_last; }
	__forceinline void _Destroy( void** first, void** last )
	{
		for( ; first != last; ++first )
			m_allocator.destroy( first );
	}
	__forceinline void** erase( void** first, void** last )
	{
		void** s = std::copy( last, end(), first );
		_Destroy( s, end() );
		m_last = s;
		return first;
	}
};

// FUNCTION: STARFLEETOP 0x00430c76
void tSFCCallback::fn_00430c76()
{
	g_008fe8d8.Enter();
	for( void** i = field_04.m_first; i != field_04.m_last; ++i )
	{
		delete *i;
	}
	((fn_00430c76_vector*)&field_04)->erase( ((fn_00430c76_vector*)&field_04)->begin(), ((fn_00430c76_vector*)&field_04)->end() );
	g_008fe8d8.Leave();
}

// FUNCTION: STARFLEETOP 0x00430ccb
void tSFCCallback::fn_00430ccb()
{
	g_008fe8d8.Enter();
	((fn_00430c76_vector*)&field_14)->erase( ((fn_00430c76_vector*)&field_14)->begin(), ((fn_00430c76_vector*)&field_14)->end() );
	g_008fe8d8.Leave();
}

// FUNCTION: STARFLEETOP 0x00430d0d
void tSFCCallback::fn_00430d0d()
{
	g_008fe8d8.Enter();
	((fn_00430c76_vector*)&field_24)->erase( ((fn_00430c76_vector*)&field_24)->begin(), ((fn_00430c76_vector*)&field_24)->end() );
	g_008fe8d8.Leave();
}

// HYPOTHESIS: the atexit registration of the global g_008f5ac0 (defined in unsorted/fn_00430981.cpp).
void fn_00430d5b();

// FUNCTION: STARFLEETOP 0x00430d4f
void fn_00430d4f()
{
	atexit(fn_00430d5b);
}

extern tSFCCallback g_008f5ac0;

// HYPOTHESIS: the atexit destructor of g_008f5ac0; VC6 makes it from the definition, which is in
// another unit, so it is written out here as the explicit destructor call.
// FUNCTION: STARFLEETOP 0x00430d5b
void fn_00430d5b()
{
	g_008f5ac0.~tSFCCallback();
}

extern bool g_008f5b89;	// HYPOTHESIS: set when a player's node changes; fn_00432470 clears it

// MATCH-ONLY: the SDK defines the guard's destructor inline; this unit needs its body to inline it.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// MATCH-ONLY: inline in the SDK; Optex.h declares it only. Its out-of-line copy (0x004297fa) is
// claimed in unsorted/tClientCharacter.cpp. The original sets no unwind state before the guard's
// release below, so the compiler knew Leave cannot throw; here that takes the throw().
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

// HYPOTHESIS: what vfunction2 receives; only the dword it reads is known.
struct fn_00430d65_message
{
	char	pad00[0x1c];
	int		field_1c;
};

// HYPOTHESIS: the 8-byte record vfunction2 queues in field_04: the message's number and the dword
// it reads from the message. Its real name is not known.
struct fn_00430d65_entry
{
	int	field_00;
	int	field_04;
};

// FUNCTION: STARFLEETOP 0x00430d65
void tSFCCallback::vfunction2( int param_1, int param_2 )
{
	tOptex::tGuard guard( &g_008fe8d8 );

	switch( param_1 )
	{
	// MATCH-ONLY: the original tests the numbers one by one, not as a range, so each case held
	// code of its own that the compiler dropped; what it said is not known.
	case 5000: { int number = param_1; }
	case 5001: { int number = param_1; }
	case 5002: { int number = param_1; }
	case 5003: { int number = param_1; }
	case 5005:
		{
			fn_00430d65_entry* entry = new fn_00430d65_entry;
			entry->field_00 = param_1;
			entry->field_04 = ((fn_00430d65_message*)param_2)->field_1c;
			((fn_00571a58_owner*)&field_04)->fn_00571a69( (int)&entry );
		}
		break;
	}

	g_008f5b89 = true;
}

// MATCH-ONLY: the cast names the pointer vector whose erase the linker kept (0x00603dee).
// FUNCTION: STARFLEETOP 0x00430dea
int tSFCCallback::fn_00430dea( int* param_1 )
{
	*param_1 = 0;
	int result = 0;

	tOptex::tGuard guard( &g_008fe8d8 );

	if( !((std::vector< void* >*)&field_04)->empty() )
	{
		fn_00430d65_entry* entry = (fn_00430d65_entry*)*((std::vector< void* >*)&field_04)->begin();
		((std::vector< void* >*)&field_04)->erase( ((std::vector< void* >*)&field_04)->begin() );
		*param_1 = entry->field_04;
		result = entry->field_00;
		delete entry;
	}

	return result;
}

// The entry type the symbol table names for the folded members of the pointer vectors; the two
// specializations are defined in unsorted/fn_0053434B.cpp and unsorted/tNetControl_00434289.cpp.
class fn_00534461_entry;
template<>
void std::vector< fn_00534461_entry* >::push_back( fn_00534461_entry* const& _X );
template<>
std::vector< fn_00534461_entry* >::iterator std::vector< fn_00534461_entry* >::insert( iterator _P, fn_00534461_entry* const& _X );

// FUNCTION: STARFLEETOP 0x00430e6b
void tSFCCallback::vfunction3( int param_1, int param_2, int param_3, int param_4 )
{
	tOptex::tGuard guard( &g_008fe8d8 );

	switch( param_1 )
	{
	case 5100:
		((std::vector< fn_00534461_entry* >*)&field_14)->push_back( (fn_00534461_entry* const&)param_1 );
		break;
	case 5101:
		((std::vector< fn_00534461_entry* >*)&field_14)->push_back( (fn_00534461_entry* const&)param_1 );
		break;
	case 5102:
		((std::vector< fn_00534461_entry* >*)&field_14)->push_back( (fn_00534461_entry* const&)param_1 );
		break;
	case 5103:
		((std::vector< fn_00534461_entry* >*)&field_14)->push_back( (fn_00534461_entry* const&)param_1 );
		break;
	}
}

// FUNCTION: STARFLEETOP 0x00430ec8
int tSFCCallback::fn_00430ec8()
{
	int result = 0;

	tOptex::tGuard guard( &g_008fe8d8 );

	if( !((std::vector< void* >*)&field_14)->empty() )
	{
		result = (int)*((std::vector< void* >*)&field_14)->begin();
		((std::vector< void* >*)&field_14)->erase( ((std::vector< void* >*)&field_14)->begin() );
	}

	return result;
}

// MATCH-ONLY: the casts below name the library vector that the fn_005717f7_vector member stands
// for. Its elements here are message numbers; the calls go to the folded copies named for
// fn_00534461_entry pointers.
// FUNCTION: STARFLEETOP 0x00430f2b
int tSFCCallback::vfunction4( int param_1 )
{
	tOptex::tGuard guard( &g_008fe8d8 );

	switch( param_1 )
	{
	case 5200:
		((std::vector< fn_00534461_entry* >*)&field_24)->push_back( (fn_00534461_entry* const&)param_1 );
		break;
	case 5201:
		((std::vector< fn_00534461_entry* >*)&field_24)->push_back( (fn_00534461_entry* const&)param_1 );
		break;
	case 5202:
		((std::vector< fn_00534461_entry* >*)&field_24)->push_back( (fn_00534461_entry* const&)param_1 );
		break;
	case 5303:
		((std::vector< fn_00534461_entry* >*)&field_24)->push_back( (fn_00534461_entry* const&)param_1 );
		break;
	case 5304:
		((std::vector< fn_00534461_entry* >*)&field_24)->push_back( (fn_00534461_entry* const&)param_1 );
		break;
	case 5305:
		((std::vector< fn_00534461_entry* >*)&field_24)->push_back( (fn_00534461_entry* const&)param_1 );
		break;
	case 5306:
		((std::vector< fn_00534461_entry* >*)&field_24)->push_back( (fn_00534461_entry* const&)param_1 );
		break;
	case 5307:
		((std::vector< fn_00534461_entry* >*)&field_24)->push_back( (fn_00534461_entry* const&)param_1 );
		break;
	case 5308:
		((std::vector< fn_00534461_entry* >*)&field_24)->push_back( (fn_00534461_entry* const&)param_1 );
		break;
	case 5309:
		((std::vector< fn_00534461_entry* >*)&field_24)->push_back( (fn_00534461_entry* const&)param_1 );
		break;
	case 5310:
		((std::vector< fn_00534461_entry* >*)&field_24)->push_back( (fn_00534461_entry* const&)param_1 );
		break;
	case 5311:
		((std::vector< fn_00534461_entry* >*)&field_24)->push_back( (fn_00534461_entry* const&)param_1 );
		break;
	case 6001:
		((std::vector< fn_00534461_entry* >*)&field_24)->push_back( (fn_00534461_entry* const&)param_1 );
		return 6100;
	}

	return 0;
}

// FUNCTION: STARFLEETOP 0x00430fe1
int tSFCCallback::fn_00430fe1()
{
	int result = 0;

	tOptex::tGuard guard( &g_008fe8d8 );

	if( !((std::vector< void* >*)&field_24)->empty() )
	{
		result = (int)*((std::vector< void* >*)&field_24)->begin();
		((std::vector< void* >*)&field_24)->erase( ((std::vector< void* >*)&field_24)->begin() );
	}

	return result;
}
