// Unit:      unsorted/fn_007197C0.cpp
// Functions: 0x007197c0 to 0x00719f30, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)
#define INTERLOCKED_OUT_OF_LINE_DESTRUCTOR	// MATCH-ONLY: 0x005d8ee4, claimed in unsorted/fn_005D8000.cpp
#define OBJECT_007197C0_OPTEX fn_004296c8_optex	// MATCH-ONLY: the destructor expands ~tOptex
#define OBJECT_007197C0_FLAG fn_007197c0_flag	// MATCH-ONLY: and ~tInterlockedScalar<bool>
#include "Common/OSVersion.h"
#include "Common/Thread/Thread.h"
#include "Common/Thread/ThreadState.h"
#include "Switch/AsyncProcedure.h"
#include "unsorted/fn_00429a18_guard.h"

// MATCH-ONLY: tInterlockedScalar<bool> under a name of its own, with its vftable stored by address. The
// constructor and the destructor below expand its members; under the SDK's name the unit emits copies of
// ~tInterlockedScalar<bool> and the deleting destructor, which the game kept built for size (0x005d8ee4,
// 0x005d8ec8).
extern const void* const g_007b4adc[];
class __declspec( novtable ) fn_007197c0_flag : public tInterlockedType<bool>
{
public:
	fn_007197c0_flag() : tInterlockedType<bool>( false )
	{
		*reinterpret_cast< const void* const** >( this ) = g_007b4adc;
	}
	~fn_007197c0_flag()
	{
	}
};

#include "unsorted/tObject_007197c0.h"

class fn_007134c0_Object;
fn_007134c0_Object* dc_GetSwitchThreadState();

// MATCH-ONLY: the destructor below expands the SDK's inline member.
template<> inline tInterlockedScalar<short>::~tInterlockedScalar()
{
}

// MATCH-ONLY: the cast undoes the placeholder type 0x007134c0 is declared with; what it returns is
// the switch's tThreadState (unsorted/fn_00713000.cpp).
// FUNCTION: STARFLEETOP 0x007197c0
nSwitch::tObject_007197c0::tObject_007197c0( int32u arg, int16 id, tConstSmartPtr<tRefCount> object ) :
	field_00( ( (tThreadState*)dc_GetSwitchThreadState() )->DefaultThreadObjectUse() ),
	field_74( NULL )
{
	fn_00719ad0( arg, id, object );
}

// FUNCTION: STARFLEETOP 0x007198a0
nSwitch::tObject_007197c0::~tObject_007197c0()
{
	fn_00719ca0();
	fn_00719a70();
}

// MATCH-ONLY: the SDK's inline members as the two functions below expand them. 0x00719ad0 and 0x00719ca0
// call the out-of-line tOptex::Enter (0x00429717), so TryEnter, Wait and Enter stand on a class that adds
// nothing to tOptex.
class fn_00719990_optex : public tOptex
{
public:
	bool TryEnter();
	void Wait();
	void Enter();
};

inline bool fn_00719990_optex::TryEnter()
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

inline void fn_00719990_optex::Wait()
{
	::WaitForSingleObject( fEvent, INFINITE );
}

inline void fn_00719990_optex::Enter()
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

// HYPOTHESIS: these two enter and leave the entry's own optex, its first member. They are no copies of
// tOptex::Enter and Leave, whose bytes they have: those are 0x00429717 and 0x004297fa, and 0x0071a5f0
// calls both 0x00429717 and 0x00719990. All their callers pass an entry.
// FUNCTION: STARFLEETOP 0x00719990
void nSwitch::tObject_007197c0::fn_00719990()
{
	( (fn_00719990_optex&)field_00 ).Enter();
}

// FUNCTION: STARFLEETOP 0x00719a70
void nSwitch::tObject_007197c0::fn_00719a70()
{
	( (tOptex&)field_00 ).Leave();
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
	fn_00429a18_guard guard( (tOptex*)&field_00 );

	(tInterlockedScalar<bool>&)field_14 = true;
	field_34 = arg;
	field_54 = id;
	field_74 = object.Get();
}

// FUNCTION: STARFLEETOP 0x00719ca0
void nSwitch::tObject_007197c0::fn_00719ca0()
{
	fn_00429a18_guard guard( (tOptex*)&field_00 );

	(tInterlockedScalar<bool>&)field_14 = false;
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
	fn_00719e00_guard guard( (tOptex*)&field_00 );

	tAsyncProcedure* procedure = (tAsyncProcedure*)field_74.Get();
	if( procedure != NULL )
	{
		procedure->vfunction4();
	}
}

// FUNCTION: STARFLEETOP 0x00719f30
void nSwitch::tObject_007197c0::fn_00719f30()
{
	fn_00719e00_guard guard( (tOptex*)&field_00 );

	tAsyncProcedure* procedure = (tAsyncProcedure*)field_74.Get();
	if( procedure != NULL )
	{
		procedure->vfunction5();
	}
}
