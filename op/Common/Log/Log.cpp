// Unit:      Common/Log/Log.cpp
// Functions: 0x0070ff30 to 0x00710cc0, 12 in op/UNITS.tsv
// Evidence:  sdk-member (an SDK library object compiled from this file has these functions)
// Profile:   sdk-release (harness/units.json)
#define XSTRING_OUT_OF_LINE_ASSIGN_CHARS	// MATCH-ONLY: assign( const char*, n ) of basic_string is called, never emitted here
#include "Common/Log/Log.h"
#include "Common/Exceptions/Validate.h"
#include "Common/OSVersion.h"
#include "Common/Thread/Optex.inl"

// HYPOTHESIS: the SDK defines this destructor inline in its header; the original inlines it
// into ~tLog.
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

namespace nLog
{

// FUNCTION: STARFLEETOP 0x0070ff30
tLog::tLog()
	: fLoggingMutex( tThreadState::GetCurThreadState()->DefaultThreadObjectUse() )
	, fOutputToEventLog( false )
	, fLogOpen( false )
	, fLogHandle( NULL )
	, fOutputToConsole( false )
	, fOutputToFile( false )
	, fErrorFileOutput( false )
	, fOutputToDebug( false )
{
}

// FUNCTION: STARFLEETOP 0x00710070
void tLog::SetupDebugOutput( bool turnOn )
{
	fOutputToDebug = turnOn;
}

// FUNCTION: STARFLEETOP 0x00710080
void tLog::SetupConsoleOutput( bool turnOn )
{
	fOutputToConsole = turnOn;
}

// FUNCTION: STARFLEETOP 0x00710140
tLog::~tLog()
{
	SetupEventLog( false, "", "" );
	SetupDebugOutput( false );
	SetupConsoleOutput( false );
}

// FUNCTION: STARFLEETOP 0x007102b0
tLog* tLog::Instance()
{
	if( fLog == 0 )
	{
		fLog = new tLog;
	}

	return fLog;
}

}
