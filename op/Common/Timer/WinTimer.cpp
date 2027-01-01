// Common/Timer/WinTimer.cpp

#include <windows.h>
#include <mmsystem.h>
#include "Common/Exceptions/Validate.h"

#include "Common/Timer/WinTimer.h"
#include "unsorted/tWinClock.h"

// FUNCTION: STARFLEETOP 0x0070f5a0
tWinTimer::tWinTimer()
	: fTimerHandle( 0 ), fpClock( new tWinClock )
{
}

// FUNCTION: STARFLEETOP 0x0070f610
// FUNCTION: STARFLEETOP 0x0070f630
tWinTimer::~tWinTimer()
{
	if (fTimerHandle != 0)
		timeKillEvent( fTimerHandle );
	delete fpClock;
	fpClock = 0;
}

// FUNCTION: STARFLEETOP 0x0070f6a0
void tWinTimer::StartTimer( int32u dueTime, int32u period, tTimerHandler* pTimerHandler )
{
	if( fTimerHandle != 0 )
		StopTimer();
	if( dueTime == 0 )
		dueTime = 1;
	fInitalTime = fpClock->GetCurrentSystemTime();
	tTimer::StartTimer( dueTime, period, pTimerHandler );
	fTimerHandle = timeSetEvent( fDueTime, 1, (LPTIMECALLBACK)WinTimerCallback, (DWORD)this, 0 );
#line 89
	validate( fTimerHandle );
}

#line 100
// FUNCTION: STARFLEETOP 0x0070f730
void tWinTimer::StartTimer( int32u dueTime, int32u period, iTimerCallbackFunc* pCallback, int32u context )
{
	if( fTimerHandle != 0 )
		StopTimer();
	if( dueTime == 0 )
		dueTime = 1;
	fInitalTime = fpClock->GetCurrentSystemTime();
	tTimer::StartTimer( dueTime, period, pCallback, context );
	fTimerHandle = timeSetEvent( fDueTime, 1, (LPTIMECALLBACK)WinTimerCallback, (DWORD)this, 0 );
#line 115
	validate( fTimerHandle );
}

// FUNCTION: STARFLEETOP 0x0070f7c0
void tWinTimer::StartTimer( int32u dueTime, int32u period, iTimerCallback* pCallback, int32u context )
{
	if( fTimerHandle != 0 )
		StopTimer();
	if( dueTime == 0 )
		dueTime = 1;
	fInitalTime = fpClock->GetCurrentSystemTime();
	tTimer::StartTimer( dueTime, period, pCallback, context );
	fTimerHandle = timeSetEvent( fDueTime, 1, (LPTIMECALLBACK)WinTimerCallback, (DWORD)this, 0 );
#line 141
	validate( fTimerHandle );
}

#line 145
// FUNCTION: STARFLEETOP 0x0070f860
void tWinTimer::ChangeTiming( int32u newDueTime, int32u newPeriod )
{
#line 148
	validate( fTimerHandle );
	tTimer::ChangeTiming( newDueTime, newPeriod );
	fTimerHandle = timeSetEvent( fDueTime, 1, (LPTIMECALLBACK)WinTimerCallback, (DWORD)this, 0 );
#line 157
	validate( fTimerHandle );
}

// FUNCTION: STARFLEETOP 0x0070f900
void tWinTimer::StopTimer()
{
	if( fTimerHandle != 0 )
	{
		timeKillEvent( fTimerHandle );
		fTimerHandle = 0;
	}
}

// FUNCTION: STARFLEETOP 0x0070f920
int32u tWinTimer::TimePassedSinceStart()
{
	return fpClock->GetCurrentSystemTime() - fInitalTime;
}
#line 190
// FUNCTION: STARFLEETOP 0x0070f940
void __stdcall tWinTimer::WinTimerCallback( unsigned int timerId, unsigned int msg, int32u user, int32u dw1, int32u dw2 )
{
	tWinTimer* winTimer = (tWinTimer*)user;
	winTimer->SignalTimerEvent();
	if( !winTimer->fTimerHasStarted )
	{
		timeKillEvent( winTimer->fTimerHandle );
		winTimer->fTimerHandle = 0;
		winTimer->fTimerHasStarted = true;
		if( winTimer->fPeriod > 0 )
		{
			winTimer->fTimerHandle = timeSetEvent( winTimer->fPeriod, 1, (LPTIMECALLBACK)WinTimerCallback, (DWORD)winTimer, 1 );
#line 210
			validate( winTimer->fTimerHandle );
		}
	}
}

#line 117 "WinTimer.cpp"
extern "C" int atexit( void ( __cdecl * )() );
void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x0070f9e0
void fn_0070f9e0()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x0070fa10
void fn_0070fa10()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x0070fa40
void fn_0070fa40()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x0070fa70
void fn_0070fa70()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x0070faa0
void fn_0070faa0()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x0070fad0
void fn_0070fad0()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x0070fb00
void fn_0070fb00()
{
	atexit( fn_004bd431 );
}
