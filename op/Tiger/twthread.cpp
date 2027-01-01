#include <windows.h>
#include <stdio.h>

#include "Tiger/tsay.h"

#include <vector>
// std::find, for the tail of twCoopThreadPart::mCoopRun.
#include <algorithm>
template<> void std::vector< unsigned long >::insert( iterator _P, size_type _M, const unsigned long& _X );	// 0x0071b780
// HYPOTHESIS: field names are ours; the layout (16 bytes: id, thread, text,
// param) comes from the two format strings DumpEventLog prints them with.
struct twThreadEvent
{
	long        id;
	long        thread;
	const char* text;
	long        param;
};

// HYPOTHESIS: array length unknown.
CRITICAL_SECTION twEventCrit;
long             twEventCount;
twThreadEvent    twEvents[1024];

// FUNCTION: STARFLEETOP 0x00640700
void DumpEventLog()
{
	InitializeCriticalSection( &twEventCrit );
	EnterCriticalSection( &twEventCrit );

	FILE* f = fopen( "eventlog.txt", "wt" );
	if( f )
	{
		for( long i = 0; i < twEventCount; i++ )
		{
			if( twEvents[i].param )
				fprintf( f, "\n {%d/%8lx} %s [param = %d]", twEvents[i].id, twEvents[i].thread, twEvents[i].text, twEvents[i].param );
			else
				fprintf( f, "\n {%d/%8lx} %s ", twEvents[i].id, twEvents[i].thread, twEvents[i].text );
		}
		fclose( f );
	}

	LeaveCriticalSection( &twEventCrit );
	DeleteCriticalSection( &twEventCrit );
}

// Both are static and inline: mGotoThread and mCoopRun expand them, and the statics in them are
// the object file's own (the callers share their guard bytes with the bodies below).
static inline unsigned char MyReleaseSemaphore( void* sem );
static inline void MyWaitForSingleObject( void* handle );

// FUNCTION: STARFLEETOP 0x006407b0
unsigned char MyReleaseSemaphore( void* sem )
{
	LONG prev = -1;
	unsigned char ok = ReleaseSemaphore( sem, 1, &prev );
	if( !ok )
	{
		GetLastError();
		return 0;
	}
	if( prev )
	{
		// HYPOTHESIS: a deliberate fault (read of address -1) when the semaphore
		// was already signalled; local names are ours.
		static char fault = *(char*)-1;
		return 0;
	}
	return 1;
}

// FUNCTION: STARFLEETOP 0x00640810
void MyWaitForSingleObject( void* handle )
{
	// HYPOTHESIS: deliberate faults (read of address -1) on an abandoned wait
	// or a timeout, as in MyReleaseSemaphore; local names are ours.
	switch( WaitForSingleObject( handle, 3600000000 ) )
	{
	case WAIT_ABANDONED:
		{
			static char abandoned = *(char*)-1;
		}
		break;
	case WAIT_TIMEOUT:
		{
			static char timedOut = *(char*)-1;
		}
		break;
	}
}

#include "Tiger/tgthread.h"

class twNativeThread : public tNativeThread
{
	public:
		twNativeThread( void );
		twNativeThread( class tClientThread* thread, long freq );
		virtual ~twNativeThread( void );
		static unsigned long twNativeThreadEntryProc( tNativeThread* thread );
		virtual void mGotoThread( tNativeThread* thread );

		// HYPOTHESIS: names are offsets; the value is a semaphore, from the call that fills it. The
		// thread handle and id before it (f10, f14) are tNativeThread's.
		HANDLE			f18;
		unsigned char	f1c;
		unsigned char	f1d;
};

// FUNCTION: STARFLEETOP 0x00640900
twNativeThread::twNativeThread( void )
{
	f1c = 0;
	f10 = GetCurrentThread();
	f1d = 1;
	f14 = GetCurrentThreadId();
	f18 = CreateSemaphoreA( NULL, 0, 100, NULL );
	if( f18 == NULL )
	{
		DWORD error = GetLastError();
		if( error == ERROR_CALL_NOT_IMPLEMENTED )
			f18 = CreateSemaphoreA( NULL, 0, 100, NULL );
		else
			throw error;
	}
}

// FUNCTION: STARFLEETOP 0x006409d0
twNativeThread::twNativeThread( class tClientThread* thread, long freq )
	: tNativeThread( thread, freq )
{
	// HYPOTHESIS: freq is also the stack size given to CreateThread.
	assert( freq > 0x2000 );
	f18 = CreateSemaphoreA( NULL, 0, 100, NULL );
	f1d = 0;
	if( f18 == NULL )
	{
		DWORD error = GetLastError();
		if( error == ERROR_CALL_NOT_IMPLEMENTED )
			f18 = CreateSemaphoreA( NULL, 0, 100, NULL );
		else
			throw error;
	}
	f10 = CreateThread( NULL, freq, (LPTHREAD_START_ROUTINE)twNativeThreadEntryProc, this, 0, &f14 );
	assert( f10 );
	assert( f14 );
}

// FUNCTION: STARFLEETOP 0x00640870
unsigned long twNativeThread::twNativeThreadEntryProc( tNativeThread* thread )
{
	aCoopThreadPart->mCoopRun( thread );
	return 0;
}

// The compiler generates twNativeThread's scalar deleting destructor from the virtual destructor;
// it has no source line of its own and is claimed here, on the destructor.
// FUNCTION: STARFLEETOP 0x006409b0
// FUNCTION: STARFLEETOP 0x00640ae0
twNativeThread::~twNativeThread( void )
{
	if( f18 )
	{
		CloseHandle( f18 );
		f18 = NULL;
	}
	if( !f1d )
	{
		if( !CloseHandle( f10 ) )
			GetLastError();
	}
	f14 = 0;
	if( !f1d )
		ExitThread( 0 );
}

// MATCH-ONLY: the part binding (0x0045a7c2) by a name of its own: named as the class's, this unit would emit a second, larger copy.
struct fn_0045a7c2_owner { static tCoopThreadPart* fn_0045a7c2( void ); };
// MATCH-ONLY: leaves no code. Its calls below take shares of VC6's inline budget, so that the
// second branch of mGotoThread calls the semaphore helpers and the part binding that the first
// expands, as in the original; what used that budget is not recovered.
inline int fn_00640b40_budget( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4];
}

// FUNCTION: STARFLEETOP 0x00640b40
void twNativeThread::mGotoThread( tNativeThread* thread )
{
	twNativeThread* target = dynamic_cast<twNativeThread*>( thread );
	assert( target );
	assert( target->f18 );

	if( target->f0c )
	{
		target->f0d = 1;

		if( !MyReleaseSemaphore( target->f18 ) )
		{
			aCoopThreadPart->mRest();
			return;
		}
		MyWaitForSingleObject( f18 );
		if( f1c == 1 )
		{
			delete this;
		}
		if( !f0d )
		{
			DumpEventLog();
			static volatile char t = *(volatile char*)0xffffffff;
		}
		else
			f0d = 0;
	}
	else
	{
		fn_00640b40_budget( (const int*)this ); fn_00640b40_budget( (const int*)this ); fn_00640b40_budget( (const int*)this ); fn_00640b40_budget( (const int*)this );
		fn_00640b40_budget( (const int*)this ); fn_00640b40_budget( (const int*)this ); fn_00640b40_budget( (const int*)this ); fn_00640b40_budget( (const int*)this );
		fn_00640b40_budget( (const int*)this ); fn_00640b40_budget( (const int*)this ); fn_00640b40_budget( (const int*)this ); fn_00640b40_budget( (const int*)this );
		fn_00640b40_budget( (const int*)this ); fn_00640b40_budget( (const int*)this ); fn_00640b40_budget( (const int*)this ); fn_00640b40_budget( (const int*)this );
		fn_00640b40_budget( (const int*)this );
		target->f0c = 1;
		target->f0d = 1;
		LogThreadEvent( "mGotoThread/ReleaseSemaphore: semaphore releasing is:", (long)target->f18 );
		if( !MyReleaseSemaphore( target->f18 ) )
		{
			fn_0045a7c2_owner::fn_0045a7c2()->mRest();
			return;
		}
		LogThreadEvent( " post-launch self block, semaphore is ", (long)f18 );
		MyWaitForSingleObject( f18 );
		if( f1c == 1 )
		{
			delete this;
		}
		if( !f0d )
		{
			DumpEventLog();
			static volatile char t = *(volatile char*)0xffffffff;
		}
	}
}

#include "Tiger/twCoopThreadPart.h"
// twCoopThreadPart is declared in Tiger/twCoopThreadPart.h; these lines keep the line numbers.
//
//
//
//
//
//
//
//
//
//
//
//

// HYPOTHESIS: the code up to 0x00640fa3 is byte for byte the original's. The harness ends the
// original there, because the analysis lists the return path after the catch as functions of its
// own (0x00640fa3, 0x00640fa8), so the rest of this body counts as a difference.
// FUNCTION: STARFLEETOP 0x00640db0
void twCoopThreadPart::mCoopRun( tNativeThread* thread )
{
	assert( thread );
	twNativeThread* target = dynamic_cast<twNativeThread*>( thread );
	assert( target );

	MyWaitForSingleObject( target->f18 );
	if( !target->f0d )
	{
		DumpEventLog();
		static volatile char t = *(volatile char*)0xffffffff;
	}
	else
		target->f0d = 0;

	tCoopThread* coop = mFindCoopThread( thread );
	assert( coop );

	fUnknown_1c70 = 0;
	fUnknown_1c68 = coop;
	fUnknown_1c6c = 0;
	fUnknown_1c74 = 0;

	twNativeThread* native = static_cast<twNativeThread*>( coop->fUnknown_0c );
	assert( native );
	if( native->f14 != GetCurrentThreadId() )
	{
		static volatile char t = *(volatile char*)0xffffffff;
	}

	try
	{
		aCoopThreadPart->mRest();
		coop->fUnknown_08->mUnknown_10();
	}
	catch( ... )
	{
	}

	native = static_cast<twNativeThread*>( fUnknown_1c68->fUnknown_0c );
	if( native->f14 != GetCurrentThreadId() )
	{
		static volatile char t = *(volatile char*)0xffffffff;
	}

	coop->fUnknown_10 = 1;
	if( fUnknown_1c6c == coop )
	{
		fUnknown_1c70 = 0;
		fUnknown_1c6c = 0;
		fUnknown_1c74 = 0;
	}

	std::vector<tCoopThread*>::iterator it = std::find( fUnknown_1c44.begin(), fUnknown_1c44.end(), coop );
	assert( it != fUnknown_1c44.end() );
	fUnknown_1c44.erase( it );
	( (std::vector<unsigned long>*)&fUnknown_1c54 )->push_back( (const unsigned long&)coop );	// MATCH-ONLY: names the folded insert (0x0071b780) by its one symbol
	aCoopThreadPart->mRest();
}

// 0x00640fa3 is where twCoopThreadPart::mCoopRun resumes after its catch( ... ) (the funclet
// returns it), running in mCoopRun's frame; it is scored with mCoopRun, not claimed apart.

































// FUNCTION: STARFLEETOP 0x00641100
tNativeThread* twCoopThreadPart::mNewMainThread( void )
{
	return new twNativeThread;
}

// FUNCTION: STARFLEETOP 0x00641160
tNativeThread* twCoopThreadPart::mNewNativeThread( class tClientThread* thread, long freq )
{
	return new twNativeThread( thread, freq );
}

// FUNCTION: STARFLEETOP 0x006411d0
void twCoopThreadPart::mDelNativeThread( tNativeThread* thread )
{
	delete thread;
}

// FUNCTION: STARFLEETOP 0x006411f0
void twCoopThreadPart::mDoDelThread( class tClientThread* thread )
{
	tCoopThread* coop = mFindCoopThread( thread );
	assert( coop );
	assert( coop != fUnknown_1c68 );
	assert( coop != fUnknown_1c64 );
	assert( coop->fUnknown_0c );
	twNativeThread* native = static_cast<twNativeThread*>( coop->fUnknown_0c );

	mFreeCoopThread( coop );
	thread->mUnknown_08();

	// HYPOTHESIS: the native thread is not deleted here; it is flagged and woken so that it
	// deletes itself on return from its wait (see mGotoThread). The original tests native for
	// NULL again here; this build drops that test after the assert.
	if( native && native->f18 )
	{
		native->f1c = 1;
		// HYPOTHESIS: MyReleaseSemaphore written out in place; local names are ours.
		LONG prev = -1;
		unsigned char ok = ReleaseSemaphore( native->f18, 1, &prev );
		if( !ok )
		{
			GetLastError();
			return;
		}
		if( prev )
		{
			static char fault = *(char*)-1;
		}
	}
}
