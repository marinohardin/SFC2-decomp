// Common/Thread/Thread.cpp
#define XSTRING_OUT_OF_LINE_COPY_BUFFER	// MATCH-ONLY: _Copy of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_ASSIGN	// MATCH-ONLY: assign of basic_string is called, never emitted here
#include "unsorted/fn_00404ece_Streambuf.h"	// MATCH-ONLY: sputc is called (0x00404ece), never emitted here
#include "unsorted/fn_0041a2f0_ostream.h"	// MATCH-ONLY: the stream's members are called, never emitted here
#include <process.h>
#include "Common/Thread/Thread.h"
// The inlined basic_string::_Tidy of the second event's name lacks the toolchain's _FROZEN
// test (the library difference noted at 0x00708820); the rest of 0x006fefd0 lines up.
// FUNCTION: STARFLEETOP 0x006fefd0
tThread::tThread() :
	fWorking( false ),
	fAlive( true ),
	fCallStackOfCallingThread( false )
{
	fThread = _beginthreadex( NULL, 0, ThreadProc, this, 0, &fThreadID );
}

// The destructor of fStartUpGuard is inlined into ~tThread; the guards inside fWorking and
// fAlive call the out-of-line copy.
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

// FUNCTION: STARFLEETOP 0x006ff170
tThread::~tThread()
{
	StopThread( 60000 );
}

#include "Common/Thread/WaitForObject.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Log/LogStream.h"
#include <stdio.h>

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

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// HYPOTHESIS: the unit's switches; no symbol names them. The first two record and compact the call
// stack of the thread that starts the work, the third catches what the work item throws, the last
// shows the call stack of the caught exception in a message box.
extern bool g_00c7fc46;
extern bool g_00c7fc47;
extern bool g_00c7fc48;
extern bool g_00c7fc49;

// The thread's own tThread, at offset 4 of the thread-local block. A placeholder name: the
// variable's address is not in the symbol table.
__declspec(thread) tThread* g_tls_0004;

// The call stack recorded with the last exception (Common/FunctionWrapper.cpp).
namespace nFunctionWrapper
{
	std::string GetExceptionCallstack();
}
void LogThreadEvent( char*, long ); typedef void (*fn_006c9980_Clear)();	// MATCH-ONLY: the SDK's empty nFunctionWrapper::ClearExceptionCallstack, folded with LogThreadEvent (0x006c9980)

// MATCH-ONLY: the string inserter as the original's library writes it (the out-of-line copy is
// 0x00404e8a), inlined in the handlers of 0x006ff710; the compiler's own <string> inserts c_str()
// instead, and is chosen unless the call is qualified.
inline std::ostream& operator<<( std::ostream& stream, const std::string& text )
{
	for( size_t i = 0; i < text.size(); ++i )
	{
		if( std::char_traits<char>::eq_int_type( std::char_traits<char>::eof(), stream.rdbuf()->sputc( text[i] ) ) )
			break;
	}
	return stream;
}

// FUNCTION: STARFLEETOP 0x006ff250
bool tThread::StartWork( iThreadCallback* workItem, int32 context )
{
	tOptex::tGuard guard( &fStartUpGuard );

	// The validate reports line 0x3d of the original file.
#line 61
	validate( workItem );
#line 133
	if( fAlive == true && !fWorking )
	{
		fWorking = true;
		fWorkItem = workItem;
		fContext = context;
		if( g_00c7fc46 )
		{
			if( g_tls_0004 != NULL )
			{
				tCallStack callStack( true );
				callStack.AddCallstack( g_tls_0004->fCallStackOfCallingThread );
				fCallStackOfCallingThread = callStack;
			}
			else
			{
				fCallStackOfCallingThread.ClearStackInfo();
				fCallStackOfCallingThread.BuildCallStack();
			}
			if( g_00c7fc47 )
			{
				fCallStackOfCallingThread.CompactStack();
			}
		}
		fWorktimeEvent.Signal();
		return true;
	}
	return false;
}

// The validate below reports line 0x73 of the original file.
#line 103
// FUNCTION: STARFLEETOP 0x006ff4f0
void tThread::StopThread( int32u waitTime )
{
	tOptex::tGuard guard( &fStartUpGuard );
	if( !fAlive )
		return;

	fAlive = false;
	fWorktimeEvent.Signal();
	if( waitTime != 0 )
	{
		tWaitForObject::tResult result = tWaitForObject::Wait( fShutdownCompleteEvent, waitTime );
		validate( result.Ready() );
	}
}
#line 180
// HYPOTHESIS: table at 0x0088c358 maps ThreadPriority to Win32 priority values.
extern int g_0088c358[];
extern "C" __declspec(dllimport) int __stdcall SetThreadPriority( void* thread, int priority );

// FUNCTION: STARFLEETOP 0x006ff6d0
void tThread::mSetPriority( ThreadPriority priority )
{
	SetThreadPriority( (void*)fThread, g_0088c358[priority] );
}

// FUNCTION: STARFLEETOP 0x006ff6f0
bool tThread::Working() const
{
	return fWorking;
}









// FUNCTION: STARFLEETOP 0x006ff700
bool tThread::Alive() const
{
	return fAlive;
}








#include "Common/Thread/WaitForObject.h"

// The code after the catch funclets, at 0x006ff9dc, is the end of this function.
//
// FUNCTION: STARFLEETOP 0x006ff710
void tThread::fn_006ff710()
{
	while( fAlive )
	{
		tWaitForObject::tResult result = tWaitForObject::Wait( fWorktimeEvent, 60000 );
		if( result.TimedOut() )
		{
			StopThread( 0 );
		}
		else if( fAlive )
		{
			if( g_00c7fc48 )
			{
				try
				{
					fWorkItem->Callback( fContext );
				}
				catch( nException::tBaseException& exception )
				{
					char message[ 256 ];
					sprintf( message, "Exception caught in tThread::Work() [Thread ID %d], and was thrown out.", ::GetCurrentThreadId() );
					exception.ReportException( message );

					const std::string callStack = nFunctionWrapper::GetExceptionCallstack();
					::operator<<( nLog::error, callStack ) << nLog::report;
					if( g_00c7fc49 )
					{
						::MessageBoxA( NULL, callStack.c_str(), "Error", MB_OKCANCEL );
					}
					( (fn_006c9980_Clear)LogThreadEvent )();
				}
				catch( ... )
				{
					try
					{
						nLog::error << "tThread::Work() [Thread ID " << ::GetCurrentThreadId()
							<< "] unhandled exception, closing down." << nLog::report;
						if( g_tls_0004 != NULL )
						{
							g_tls_0004->fCallStackOfCallingThread.CompactStack();
							nLog::error << g_tls_0004->fCallStackOfCallingThread << nLog::report;
						}

						const std::string callStack = nFunctionWrapper::GetExceptionCallstack();
						::operator<<( nLog::error, callStack ) << nLog::report;
						if( g_00c7fc49 )
						{
							::MessageBoxA( NULL, callStack.c_str(), "Error", MB_OKCANCEL );
						}
						( (fn_006c9980_Clear)LogThreadEvent )();
					}
					catch( ... )
					{
					}
					HANDLE process = ::GetCurrentProcess();
					::TerminateProcess( process, 1 );
				}
			}
			else
			{
				fWorkItem->Callback( fContext );
			}
		}
		if( g_00c7fc46 )
		{
			fCallStackOfCallingThread.ClearStackInfo();
		}
		fWorking = false;
	}
	fShutdownCompleteEvent.Signal();
}

// FUNCTION: STARFLEETOP 0x006ffa70
unsigned int __stdcall tThread::ThreadProc( void* param )
{
	g_tls_0004 = (tThread*)param;
	g_tls_0004->fn_006ff710();
	return 0;
}
