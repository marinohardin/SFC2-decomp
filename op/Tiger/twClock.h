//	twClock.h: twClock, the Windows clock part, and its timer slots.
// Evidence:  RTTI (base tClockPart), vftable 0x00798708; twclock.cpp defines it.

#ifndef twClock_h
#define twClock_h

#include <windows.h>

#include "Tiger/tclock.h"

class tTimerResponse;

// HYPOTHESIS: one timer slot of mSetTimer and mTimerReceiver (20 bytes); the response at 0x00,
// the timer id at 0x04; 0x08 is unsigned (mTimerReceiver tests it with jbe); the meanings of the others are unknown.
struct	twClockResponderDesc
{
	tTimerResponse	*fUnknown_00;
	int32s	fUnknown_04;
	int32u	fUnknown_08;
	int32s	fUnknown_0c;
	int32s	fUnknown_10;
};

// HYPOTHESIS: the slot count; mActivate clears 100 slots, 0x00c3cdf8 to 0x00c3d5c8.
#define	kClockResponderMax	100

class	twClock : public tClockPart
{
	public:
									twClock		( void );
		virtual						~twClock	( void );

		virtual		iTruth	mIsValid	( void );
		virtual		iTruth	mIsReady	( void );
		virtual		iTruth	mIsCommon	( tPart *otherPart );
		virtual		void	mActivate	( void );
		virtual		void	mDeactivate	( void );
		virtual		double	mGetMicroseconds	( void );
		virtual		void	mSetTimer	( long, long, tTimerResponse *, long );
		virtual		void	mSetTimer	( long, long, tTimerResponse * );
		virtual		void	mForgetTimer	( tTimerResponse * );

		iTruth			fHasPerformanceCounter;
		int32u			fUnknown_10;
		double			fPerformanceFrequency;

		static	void	CALLBACK	mTimerReceiver	( UINT id, UINT msg, DWORD user, DWORD dw1, DWORD dw2 );

	private:
		static	twClockResponderDesc	fResponseList[ kClockResponderMax ];
		static	int16s					fNumberOfRunningTimers;
};

// MATCH-ONLY: the class's implicit or inline empty destructor, written out to carry the claim;
// the original's deleting destructor calls ~tClockPart directly, so it adds no code of its own.
// FUNCTION: STARFLEETOP 0x00434ef2
inline twClock::~twClock( void )
{
}

typedef char twClockResponderDesc_size_is_0x14[ sizeof( twClockResponderDesc ) == 0x14 ? 1 : -1 ];
// HYPOTHESIS: 0x20 bytes: tClockPart ends at +0x0c (tPart's size) and the double is at +0x18.
typedef char twClock_size_is_0x20[ sizeof( twClock ) == 0x20 ? 1 : -1 ];

#endif	// twClock_h
