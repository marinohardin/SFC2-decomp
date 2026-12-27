// Unit:      unsorted/fn_00719AD0.cpp
// Functions: 0x00719ad0 to 0x00719f30, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/Thread/ThreadState.h"
#include "Switch/AsyncProcedure.h"
#include "unsorted/fn_00429a18_guard.h"
#include "unsorted/tObject_007197c0.h"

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

template< class tnPtr >
inline tnPtr* tConstSmartPtr<tnPtr>::operator=( const tnPtr* pPtr )
{
	if( fObject != pPtr )
	{
		if( fObject != NULL )
		{
			fObject->Release();
		}

		if( pPtr != NULL )
		{
			fObject = const_cast< tnPtr* >( pPtr );
			fObject->AddRef();
		}
		else
		{
			fObject = NULL;
		}
	}

	return fObject;
}

// FUNCTION: STARFLEETOP 0x00719ad0
void nSwitch::tObject_007197c0::fn_00719ad0( int32u arg, int16 id, tConstSmartPtr<tRefCount> object )
{
	fn_00429a18_guard guard( &field_00 );

	field_14 = true;
	field_34 = arg;
	field_54 = id;
	field_74 = object.Get();
}

// FUNCTION: STARFLEETOP 0x00719ca0
void nSwitch::tObject_007197c0::fn_00719ca0()
{
	fn_00429a18_guard guard( &field_00 );

	field_14 = false;
	field_54 = 0;
	field_74 = NULL;
}

// MATCH-ONLY: the two functions below expand the SDK's inline tOptex::Enter, while the two above call
// its out-of-line copy (0x00429717). With the body on tOptex itself the unit would emit a second copy
// of it, so it stands on a class that adds nothing to tOptex, with its own guard.
class fn_00719e00_optex : public tOptex
{
public:
	void Enter();
};

inline void fn_00719e00_optex::Enter()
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

class fn_00719e00_guard
{
public:
	fn_00719e00_guard( tOptex* optex )
		: fOptex( optex )
	{
		Enter();
	}

	~fn_00719e00_guard()
	{
		if( fNeedToLeave )
		{
			fOptex->Leave();
		}
	}

	void Enter()
	{
		fNeedToLeave = true;
		static_cast< fn_00719e00_optex* >( fOptex )->Enter();
	}

protected:
	bool	fNeedToLeave;
	tOptex*	fOptex;
};

// HYPOTHESIS: the object at +0x74 is a tAsyncProcedure: the calls here and in 0x0071a060 fit slots 1,
// 3 and 4 of its vtable.
// FUNCTION: STARFLEETOP 0x00719e00
void nSwitch::tObject_007197c0::fn_00719e00()
{
	fn_00719e00_guard guard( &field_00 );

	tAsyncProcedure* procedure = (tAsyncProcedure*)field_74.Get();
	if( procedure != NULL )
	{
		procedure->vfunction4();
	}
}

// FUNCTION: STARFLEETOP 0x00719f30
void nSwitch::tObject_007197c0::fn_00719f30()
{
	fn_00719e00_guard guard( &field_00 );

	tAsyncProcedure* procedure = (tAsyncProcedure*)field_74.Get();
	if( procedure != NULL )
	{
		procedure->vfunction5();
	}
}
