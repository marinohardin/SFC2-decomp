// Unit:      Common/Log/Log.cpp
// Functions: 0x0070ff30 to 0x00710cc0, 12 in op/UNITS.tsv
// Evidence:  sdk-member (an SDK library object compiled from this file has these functions)
// Profile:   sdk-release (harness/units.json)
#define XSTRING_OUT_OF_LINE_GROW	//MATCH-ONLY: _Grow of basic_string is called, never emitted here
#define FN_0041A2F0_OSTREAM_TWO_FLUSHES	// MATCH-ONLY: and LogToDebugOut calls it (0x0074db3a)
#define FN_0041A2F0_OSTREAM_INLINE_FLUSH	// MATCH-ONLY: LogToFile expands flush
#define FN_0041A2F0_OSTREAM_INLINE_DESTRUCTOR	// MATCH-ONLY: LogToFile expands the file stream's destructor
#include "unsorted/fn_00402e5d_streambuf.h"	// MATCH-ONLY: sputc (0x00404ece) and the destructor (0x00402e5d) are called, never emitted here
#include "unsorted/fn_0041a2f0_ostream.h"	// MATCH-ONLY: the stream's other members are called, never emitted here
#include "unsorted/fn_004034a5_filebuf.h"	// MATCH-ONLY: the file buffer's members are called, never emitted here
#include "unsorted/fn_0042d292_stringstream.h"	// MATCH-ONLY: the string stream's members are called, never emitted here
#include <stdio.h>
#include <time.h>
#include "Common/Log/Log.h"
#include "Common/Exceptions/Validate.h"
#include "Common/OSVersion.h"
#include "Common/Thread/Optex.inl"

// MATCH-ONLY: the library's endl on the expanded flush, for the one use the original expands down to it.
inline std::ostream& fn_00710870_endl( std::ostream& _O )
{
	_O.put( '\n' );
	_O.ExpandedFlush();
	return ( _O );
}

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

// FUNCTION: STARFLEETOP 0x00710090
void tLog::SetupEventLog( bool turnOn, const std::string& serverName, const std::string source )
{
	if( fOutputToEventLog == turnOn )
	{
		return;
	}

	fOutputToEventLog = turnOn;

	if( fOutputToEventLog )
	{
		const char* server = NULL;
		if( !serverName.empty() )
		{
			server = serverName.c_str();
		}

		fLogHandle = ::RegisterEventSource( server, source.c_str() );
		if( fLogHandle != NULL )
		{
			fLogOpen = true;
		}
	}
	else
	{
		if( fLogHandle != NULL )
		{
			::DeregisterEventSource( fLogHandle );
		}
	}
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

// HYPOTHESIS: the SDK defines these members inline in its header; the original expands them all
// in LogReport.
inline bool tOptex::TryEnter()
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

inline void tOptex::Wait()
{
	::WaitForSingleObject( fEvent, INFINITE );
}

inline void tOptex::Enter()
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

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// MATCH-ONLY: the string inserter as the original's library writes it (the out-of-line copy is
// 0x00404e8a), inlined in LogToFile; as in Common/Thread/Thread.cpp.
inline std::ostream& operator<<( std::ostream& stream, const std::string& text )
{
	for( size_t i = 0; i < text.size(); ++i )
	{
		if( std::char_traits<char>::eq_int_type( std::char_traits<char>::eof(), stream.rdbuf()->sputc( text[i] ) ) )
			break;
	}
	return stream;
}

// MATCH-ONLY: the same inserter for LogToConsole, where the original expands sputc as well.
// fn_00402e5d_streambuf.h keeps the library's body of sputc under this second name.
inline std::ostream& fn_emit_00404e8a( std::ostream& stream, const std::string& text )
{
	for( size_t i = 0; i < text.size(); ++i )
	{
		if( std::char_traits<char>::eq_int_type( std::char_traits<char>::eof(), stream.rdbuf()->fn_sputc_unused( text[i] ) ) )
			break;
	}
	return stream;
}

// The library's std::cout, by the name unsorted/fn_0074D000.cpp uses.
extern std::ostream g_00c803e0;

namespace nLog
{

// FUNCTION: STARFLEETOP 0x00710320
void tLog::LogReport( tEventType eventType,
					const std::string& description,
					int16u category,
					int32u eventID,
					nDataStore::tBuffer* rawData )
{
	tOptex::tGuard guard( &fLoggingMutex );

	if( fOutputToFile || ( fErrorFileOutput && eventType == kErrorEvent ) )
	{
		LogToFile( eventType, description, category, eventID, rawData );
	}

	if( fOutputToEventLog )
	{
		LogToEventLog( eventType, description, category, eventID, rawData );
	}

	if( fOutputToConsole )
	{
		LogToConsole( eventType, description, category, eventID, rawData );
	}

	if( fOutputToDebug )
	{
		LogToDebugOut( eventType, description, category, eventID, rawData );
	}
}

// FUNCTION: STARFLEETOP 0x00710510
void tLog::LogToFile( tEventType eventType,
					const std::string& description,
					int16u category,
					int32u eventID,
					nDataStore::tBuffer* rawData )
{
	std::ofstream file( fFileName.c_str(), std::ios::out | std::ios::app );

	if( file.good() )
	{
		time_t now = time( NULL );
		struct tm* localTime = localtime( &now );

		char timeText[32];
		sprintf( timeText, "%02d:%02d:%02d ", localTime->tm_hour, localTime->tm_min, localTime->tm_sec );

		file << timeText << GetEventTypeString( eventType ) << ": " << description << std::endl;
		file.ExpandedFlush();
	}
}

// FUNCTION: STARFLEETOP 0x007107d0
void tLog::LogToEventLog( tEventType eventType,
						const std::string& description,
						int16u category,
						int32u eventID,
						nDataStore::tBuffer* rawData )
{
	if( fLogOpen )
	{
		WORD type;

		switch( eventType )
		{
		case kErrorEvent:
			type = EVENTLOG_ERROR_TYPE;
			break;
		case kWarningEvent:
			type = EVENTLOG_WARNING_TYPE;
			break;
		case kInformationEvent:
		case kDebugEvent:
			type = EVENTLOG_INFORMATION_TYPE;
			break;
		case kAuditSuccess:
			type = EVENTLOG_AUDIT_SUCCESS;
			break;
		case kAuditFailure:
			type = EVENTLOG_AUDIT_FAILURE;
			break;
		default:
			// MATCH-ONLY: the original reads the argument again here.
			type = static_cast<WORD>( *static_cast<const volatile tEventType*>( &eventType ) );
			break;
		}

		const char* message = description.c_str();
		::ReportEvent( fLogHandle, type, category, eventID, NULL, 1, 0, &message, NULL );
	}
}

// FUNCTION: STARFLEETOP 0x00710870
void tLog::LogToConsole( tEventType eventType,
						const std::string& description,
						int16u category,
						int32u eventID,
						nDataStore::tBuffer* rawData )
{
	fn_emit_00404e8a( fn_emit_00404e8a( g_00c803e0, GetEventTypeString( eventType ) ) << ": ", description ) << fn_00710870_endl;
}

// FUNCTION: STARFLEETOP 0x00710a60
void tLog::LogToDebugOut( tEventType eventType,
						const std::string& description,
						int16u category,
						int32u eventID,
						nDataStore::tBuffer* rawData )
{
	std::stringstream stream;

	// MATCH-ONLY: the cast selects the inserter above; without it VC6 takes the template of its own <string>.
	static_cast<std::ostream&>( stream ) << GetEventTypeString( eventType ) << ": " << description << std::endl;
	::OutputDebugString( stream.str().c_str() );
}

// FUNCTION: STARFLEETOP 0x00710cc0
std::string tLog::GetEventTypeString( tEventType eventType )
{
	switch( eventType )
	{
	case kErrorEvent:
		return "Error!";
	case kWarningEvent:
		return "Warning";
	case kInformationEvent:
		return "Info";
	case kDebugEvent:
		return "Debug";
	case kAuditSuccess:
		return "Audit Success";
	case kAuditFailure:
		return "Audit Failed";
	default:
		return "";
	}
}

}
