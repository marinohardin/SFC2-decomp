//	tatomic.cpp: tAtomicLock, a one-bit lock taken with an interlocked bit test and set.

#include "Tiger/tatomic.h"

// MATCH-ONLY: tatomic.h now declares tAtomicLock; these lines are kept so line numbers stay.






// X86-ASSEMBLY: a port to any other processor must replace this helper.
// Does: Sets bit 0 of *lockPtr, in one step that no other processor can interrupt.
// In: lockPtr, the address of the lock.
// Out: eax is the bit as it was: 0 if the lock was free and is now taken, 1 if somebody else
//   has it.
// Changes: eax and the flags.
// Uses: x86.
// Replace with: an atomic "or" with 1 that returns the old value (InterlockedOr, or fetch_or
//   on a std::atomic), then its bit 0. It must also keep other reads and writes from moving
//   across it, as the x86 one does.
static inline int	atomicTestAndSet( int32u *lockPtr )
{
	__asm
	{
		push	ecx
		mov		eax, 0
		mov		ecx, lockPtr
		lock bts	word ptr [ecx], 0
		jnc		wasClear
		mov		eax, 1
	wasClear:
		pop		ecx
	}
}


// FUNCTION: STARFLEETOP 0x00628e90
tAtomicLock::tAtomicLock( void )
{
	clib::memset( fReserved, 0, sizeof(fReserved) );
	fLock = 0;
}

// FUNCTION: STARFLEETOP 0x00628ee0
tAtomicLock::~tAtomicLock( void )
{
}

// FUNCTION: STARFLEETOP 0x00628ef0
iTruth	tAtomicLock::mAcquire( void )
{
	iTruth	acquired = !atomicTestAndSet( &fLock );
	return acquired;
}

// FUNCTION: STARFLEETOP 0x00628f20
void	tAtomicLock::mRelease( void )
{
	fLock = 0;
}
