// Unit:      unsorted/fn_00716FF0.cpp
// Functions: 0x00716ff0 to 0x00716ff0, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define SWITCH_ADDRESS_COPY	// MATCH-ONLY: declares 0x00717170

#include "Common/OSVersion.h"
#include "unsorted/fn_00429a18_guard.h"
#include "unsorted/fn_00717300_owner.h"
#include "unsorted/fn_00727690_objm30.h"
#include "unsorted/nSwitch__tAddress.h"

// The SDK's inline members of tOptex, which this unit expands.
inline bool tOptex::TryEnter()
{
	if( fUse == tThreadState::kIgnoreThreadObject )
	{
		return false;
	}

	if( fUseCriticalSections )
	{
		return false;
	}

	int32u threadId = ::GetCurrentThreadId();

	bool thisThreadOwnsTheOptex = false;
	int32u spinCount = fpSharedInfo->fSpinCount;

	do
	{
		thisThreadOwnsTheOptex = ( 0 == ( *( OSSPECIFIC::OS_InterlockedCompareExchange ) )( &fpSharedInfo->fLockCount, 1, 0 ) );

		if( thisThreadOwnsTheOptex )
		{
			fpSharedInfo->fThreadId = threadId;
			fpSharedInfo->fRecurseCount = 1;
		}
		else
		{
			if( fpSharedInfo->fThreadId == threadId )
			{
				::InterlockedIncrement( &fpSharedInfo->fLockCount );
				fpSharedInfo->fRecurseCount++;
				thisThreadOwnsTheOptex = TRUE;
			}
		}
	} while( !thisThreadOwnsTheOptex && ( spinCount-- > 0 ) );

	return( thisThreadOwnsTheOptex );
}

inline void tOptex::Wait()
{
	::WaitForSingleObject( fEvent, INFINITE );
}

inline void tOptex::Enter()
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
			Wait();

			fpSharedInfo->fThreadId = threadId;
			fpSharedInfo->fRecurseCount = 1;
		}
	}
}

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

// HYPOTHESIS: the assignment of nSwitch::tAddress, under the placeholder class and signature its
// callers use: it copies the other address under the lock and returns this object.
// FUNCTION: STARFLEETOP 0x00716ff0
int fn_00727690_objm30::fn_00716ff0(int a1)
{
	fn_00429a18_guard guard( &( (fn_00717300_owner*)this )->field_14 );

	if( this != (fn_00727690_objm30*)a1 )
	{
		( (nSwitch::tAddress*)this )->fn_00717170( *(const nSwitch::tAddress*)a1 );
	}

	return (int)this;
}
