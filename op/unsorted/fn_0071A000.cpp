// Unit:      unsorted/fn_0071A000.cpp
// Functions: 0x0071a060 to 0x0071a490, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/Thread/Optex.h"
#include "Common/Thread/ThreadState.h"
#include "Switch/AsyncProcedure.h"

// MATCH-ONLY: the SDK's inline tOptex::Enter, whose out-of-line copy is 0x00429717, on a class that
// adds nothing to tOptex, so that the unit emits no second copy of it.
class fn_0071a060_optex : public tOptex
{
public:
	void Enter();
};

#define GUARD_ENTER_OPTEX fn_0071a060_optex
#include "unsorted/fn_00429a18_guard.h"
#include "unsorted/tObject_007197c0.h"

inline void fn_0071a060_optex::Enter()
{
	if( fUse == tThreadState::kIgnoreThreadObject )
	{
		return;
	}

	if( fUseCriticalSections )
	{
		::EnterCriticalSection( &( fpSharedInfo->fCriticalSection ) );
		return;
	}

	if( TryEnter() )
	{
		return;
	}

	int32u threadId = ::GetCurrentThreadId();

	if( ::InterlockedIncrement( &fpSharedInfo->fLockCount ) == 1 )
	{
		fpSharedInfo->fThreadId = threadId;
		fpSharedInfo->fRecurseCount = 1;
	}
	else
	{
		if( fpSharedInfo->fThreadId == threadId )
		{
			fpSharedInfo->fRecurseCount++;
		}
		else
		{
			::WaitForSingleObject( fEvent, INFINITE );

			fpSharedInfo->fThreadId = threadId;
			fpSharedInfo->fRecurseCount = 1;
		}
	}
}

// HYPOTHESIS: the SDK defines it inline in its header; the original inlines it here.
inline void tOptex::Leave()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections )
		{
			::LeaveCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		else
		{
			--fpSharedInfo->fRecurseCount;
			if( fpSharedInfo->fRecurseCount > 0 )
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
}

// HYPOTHESIS: the object at +0x74 is a tAsyncProcedure, and the parameters are those of its slot 1.
// FUNCTION: STARFLEETOP 0x0071a060
void nSwitch::tObject_007197c0::fn_0071a060( int16 param_1, int32 param_2 )
{
	fn_00429a18_guard guard( &field_00 );

	tAsyncProcedure* procedure = (tAsyncProcedure*)field_74.Get();
	if( procedure != NULL )
	{
		procedure->vfunction2( param_1, param_2 );
	}
}
