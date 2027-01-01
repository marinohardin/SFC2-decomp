// Common/Timer/HeartbeatTimer.cpp

#include "Common/Timer/HeartbeatTimer.h"
#include "unsorted/tWinClock.h"
#include "Common/Thread/ThreadState.h"
#include "Common/Exceptions/Validate.h"
template<> void tFunctionCallback<long>::Callback( long result );	// 0x006f6740, unsorted/fn_006F6000.cpp
// HYPOTHESIS: the SDK defines these destructors inline in its headers; the original inlines
// all three into ~tHeartbeatTimerData.
template< typename tnResult >
inline tCallback<tnResult>::~tCallback()
{}

template< typename tnResult >
inline tFunctionCallback<tnResult>::~tFunctionCallback()
{}

inline tOptex::~tOptex()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections && fpSharedInfo != NULL )
		{
			::DeleteCriticalSection( &fpSharedInfo->fCriticalSection );
		}

		if( fEvent != NULL )
		{
			::CloseHandle( fEvent );
		}

		if( fFileMapping == NULL )
		{
			delete fpSharedInfo;
		}
		else
		{
			::UnmapViewOfFile( fpSharedInfo );
			::CloseHandle( fFileMapping );
		}
	}
}

// FUNCTION: STARFLEETOP 0x006f5820
// FUNCTION: STARFLEETOP 0x006f5810
// FUNCTION: STARFLEETOP 0x006f5800
tHeartbeatTimer::tHeartbeatTimerData::iPtr tHeartbeatTimer::tHeartbeatTimerData::fHeartbeatTimerData;

// FUNCTION: STARFLEETOP 0x006f5860
tHeartbeatTimer::tHeartbeatTimerData* tHeartbeatTimer::tHeartbeatTimerData::Instance()
{
	if( fHeartbeatTimerData.get() == 0 )
	{
		fHeartbeatTimerData = iPtr( new tHeartbeatTimerData );
	}
	return fHeartbeatTimerData.get();
}

// FUNCTION: STARFLEETOP 0x006f5950
tHeartbeatTimer::tHeartbeatTimerData::tHeartbeatTimerData() :
	fThreadCB( OnAutoRunHB ),
	fAutoRunFrequency( 0 )
{
	fpClock = new tWinClock;
}

// FUNCTION: STARFLEETOP 0x006f5a10
tHeartbeatTimer::tHeartbeatTimerData::~tHeartbeatTimerData()
{
	delete fpClock;
}
// MATCH-ONLY: the expanded Enter stands on a class that adds nothing to tOptex; the others call the copy at 0x00429717.
class fn_006f5b00_optex : public tOptex { public: void Enter(); };
#define GUARD_ENTER_OPTEX fn_006f5b00_optex
inline void tOptex::Wait()
{
	::WaitForSingleObject( fEvent, INFINITE );
}

inline void fn_006f5b00_optex::Enter()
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
#include "unsorted/fn_00429a18_guard.h"
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// FUNCTION: STARFLEETOP 0x006f5b00
tHeartbeatTimer::tHeartbeatTimer() :
	fLastTime( 0 ),
	fInitalTime( 0 )
{
	fHBData = tHeartbeatTimerData::Instance();
	fn_00429a18_guard guard( &fHBData->fAccessGlobalData );

	fTimerIndex = fHBData->fTimers.size();
	fHBData->fTimers.push_back( NULL );
}


// FUNCTION: STARFLEETOP 0x006f5c50
// FUNCTION: STARFLEETOP 0x006f5c70
tHeartbeatTimer::~tHeartbeatTimer()
{
	fn_00429a18_guard guard( &fHBData->fAccessGlobalData );

	fHBData->fTimers[ fTimerIndex ] = NULL;
}

// FUNCTION: STARFLEETOP 0x006f5da0
void tHeartbeatTimer::StartTimer( int32u dueTime, int32u period, tTimerHandler* pTimerHandler )
{
	fn_00429a18_guard guard( &fHBData->fAccessGlobalData );

	fLastTime = fInitalTime = fHBData->fpClock->GetCurrentSystemTime();
	tTimer::StartTimer( dueTime, period, pTimerHandler );
	fHBData->fTimers[ fTimerIndex ] = this;
}

// FUNCTION: STARFLEETOP 0x006f5ee0
void tHeartbeatTimer::StartTimer( int32u dueTime, int32u period, iTimerCallbackFunc* pCallback, int32u context )
{
	fn_00429a18_guard guard( &fHBData->fAccessGlobalData );

	fLastTime = fInitalTime = fHBData->fpClock->GetCurrentSystemTime();
	tTimer::StartTimer( dueTime, period, pCallback, context );
	fHBData->fTimers[ fTimerIndex ] = this;
}

// FUNCTION: STARFLEETOP 0x006f6020
void tHeartbeatTimer::StartTimer( int32u dueTime, int32u period, iTimerCallback* pCallback, int32u context )
{
	fn_00429a18_guard guard( &fHBData->fAccessGlobalData );

	fLastTime = fInitalTime = fHBData->fpClock->GetCurrentSystemTime();
	tTimer::StartTimer( dueTime, period, pCallback, context );
	fHBData->fTimers[ fTimerIndex ] = this;
}

// FUNCTION: STARFLEETOP 0x006f6160
void tHeartbeatTimer::ChangeTiming( int32u newDueTime, int32u newPeriod )
{
	fn_00429a18_guard guard( &fHBData->fAccessGlobalData );

#line 123
	validate( fHBData->fTimers[fTimerIndex] );
#line 213 "HeartbeatTimer.cpp"
	tTimer::ChangeTiming( newDueTime, newPeriod );
	fLastTime = fInitalTime = fHBData->fpClock->GetCurrentSystemTime();
}

// FUNCTION: STARFLEETOP 0x006f62c0
void tHeartbeatTimer::StopTimer()
{
	fn_00429a18_guard guard( &fHBData->fAccessGlobalData );

	tTimer::StopTimer();
	fHBData->fTimers[ fTimerIndex ] = NULL;
	fLastTime = fInitalTime = 0;
}

namespace OSSPECIFIC
{
	extern LONG (*OS_InterlockedCompareExchange)( LPLONG Destination, LONG Exchange, LONG Comperand );
}

// MATCH-ONLY: TimePassedSinceStart expands the SDK's inline tOptex::TryEnter as well, which the other
// functions of this unit call out of line (0x00429785). With the body on tOptex itself the unit would
// emit a second copy of it, so it stands on a class that adds nothing to tOptex, with its own guard.
class fn_006f6400_optex : public tOptex
{
public:
	bool TryEnter();
	void Enter();
};

inline bool fn_006f6400_optex::TryEnter()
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

inline void fn_006f6400_optex::Enter()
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

class fn_006f6400_guard
{
public:
	fn_006f6400_guard( tOptex* optex )
		: fOptex( optex )
	{
		Enter();
	}

	~fn_006f6400_guard()
	{
		if( fNeedToLeave )
		{
			fOptex->Leave();
		}
	}

	void Enter()
	{
		fNeedToLeave = true;
		static_cast< fn_006f6400_optex* >( fOptex )->Enter();
	}

protected:
	bool	fNeedToLeave;
	tOptex*	fOptex;
};

// FUNCTION: STARFLEETOP 0x006f6400
int32u tHeartbeatTimer::TimePassedSinceStart()
{
	fn_006f6400_guard guard( &fHBData->fAccessGlobalData );

	int32u elapsed = fHBData->fpClock->GetCurrentSystemTime();
	elapsed -= fInitalTime;
	return elapsed;
}

// FUNCTION: STARFLEETOP 0x006f6580
void tHeartbeatTimer::OnAutoRunHB( int32 context )
{
	tHeartbeatTimerData* data = tHeartbeatTimerData::Instance();

	while ( data->fThread.Alive() && data->fThread.Working() )
	{
		Heartbeat();
		Sleep( context );
	}
}

// FUNCTION: STARFLEETOP 0x006f65d0
void tHeartbeatTimer::Heartbeat()
{
	tHeartbeatTimerData* data = tHeartbeatTimerData::Instance();
	tOptex::tGuard guard( &data->fAccessGlobalData );

	int32u currentTime = data->fpClock->GetCurrentSystemTime();

	for( int32u i = 0; i < data->fTimers.size(); i++ )
	{
		tHeartbeatTimer* pTimer = data->fTimers[i];
		if( pTimer )
		{
			int32u elapsed = currentTime - pTimer->fLastTime;
			bool signal = false;
			if( !pTimer->fTimerHasStarted )
			{
				if( elapsed > pTimer->fDueTime )
				{
					pTimer->fTimerHasStarted = true;
					signal = true;
				}
			}
			else if( elapsed > pTimer->fPeriod )
			{
				signal = true;
			}

			if( signal )
			{
				pTimer->SignalTimerEvent();
				if( pTimer->fPeriod > 0 )
				{
					pTimer->fLastTime = data->fpClock->GetCurrentSystemTime();
				}
				else
				{
					data->fTimers[i] = NULL;
				}
			}
		}
	}
}
