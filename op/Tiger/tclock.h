//	tclock.h: tClockPart, the part that gives the time.

#ifndef	tclock_h
#define	tclock_h

// tsay.h carries tpart.h and the part binding macros.
#include "Tiger/tsay.h"

class	tTimerResponse;

class	tClockPart : public tPart
{
	public:
		// GenAbstractBinding( tClockPart ) written out: Test_tClockPart has its own address in the exe.
		static tClockPart *Search_tClockPart( void );
		static iTruth Test_tClockPart( void );

#ifdef TCLOCKPART_INLINE_DESTRUCTOR	// MATCH-ONLY: unsorted/twClock.cpp expands it.
		virtual				~tClockPart			( void ) {}
#else
		virtual				~tClockPart			( void );
#endif

		// RTTI .?AVTimerException@tClockPart@@: one catchable type, thrown as a 1-byte temporary.
		class	TimerException {};

		// HYPOTHESIS: the first virtual after tPart's is twClock::mGetMicroseconds (vtable +0x18).
		virtual		double	mGetMicroseconds	( void ) = 0;
		// tMouseMgr_Ex sets its timer through vtable +0x1c (three arguments) and forgets it
		// through +0x20. HYPOTHESIS: the four-argument mSetTimer is twClock's own; an overload
		// declared here would sit beside this one, before mForgetTimer.
		virtual		void	mSetTimer			( long, long, tTimerResponse * ) = 0;
		virtual		void	mForgetTimer		( tTimerResponse * ) = 0;
};

// FUNCTION: STARFLEETOP 0x004c466a
inline tClockPart *tClockPart::Search_tClockPart( void )
{
	static	tClockPart	*partCachePtr = (tClockPart*) NULL;
	if (partCachePtr)	return	partCachePtr;
	else
	{
		for( int idx = 0; idx<tPart::fStaticPartActivateCount; idx++)
		{
			tClockPart	*bindResult = dynamic_cast< tClockPart *>(tPart::fStaticPartActivateList[idx] );
			if (bindResult)
			{
				tPart::mAddToPartCachePtrList( (tPart**)&partCachePtr );
				partCachePtr = bindResult;
				return bindResult;
			}
		}
		throw	tPartBindingException();
		return (kFalse);
	}
}

#define	aClockPart	(BindPart(tClockPart))

#endif	// #ifndef tclock_h
