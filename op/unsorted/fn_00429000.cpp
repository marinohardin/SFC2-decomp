// Unit:      unsorted/fn_00429000.cpp
// Functions: 0x004290da to 0x00429a18, 17 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include <windows.h>
#include "Common/Thread/Optex.h"
#include "Common/Exceptions/Validate.h"
#include "Common/OSVersion.h"

inline void tOptex::SetSpinCount( int32u spinCount )
{
	if( fUse == tThreadState::kIgnoreThreadObject )
	{
		return;
	}

	// No spinning on single CPU machines
	if( fProccessorState == kMultiProccessor )
	{
		::InterlockedExchange( (long*) &fpSharedInfo->fSpinCount, spinCount );
	}
}

// FUNCTION: STARFLEETOP 0x00429403
inline void tOptex::CommonConstructor( tThreadState::eUse use, int32u spinCount, bool unicode, const void* pName )
{
	fUse = use;

	if( fUse == tThreadState::kIgnoreThreadObject )
	{
		return;
	}

	if( fProccessorState == kNotSet )
	{
		// This is the 1st object constructed, get the number of CPUs
		SYSTEM_INFO sysInfo;
		::GetSystemInfo( &sysInfo );
		// MATCH-ONLY: validate( sysInfo.dwNumberOfProcessors > 0 ) written out, as in
		// Common/Thread/Optex.inl: the original's check names its file and line as below.
		if( !(sysInfo.dwNumberOfProcessors > 0) )
		{
			nException::tValidationFailed failed( "sysInfo.dwNumberOfProcessors > 0", "..\\..\\Common\\Thread\\Optex.cpp", 148 );
			failed.ReportException();
		}

		if( sysInfo.dwNumberOfProcessors == 1 )
		{
			fProccessorState = kSingleProccessor;
		}
		else
		{
			fProccessorState = kMultiProccessor;
		}

		fTreatWindows98As95 = false;

		fIsWindows95		= tOSVersion::Instance()->IsWindows95();
		fIsWindows98		= tOSVersion::Instance()->IsWindows98();
	}

	fUseCriticalSections = fIsWindows95;
	if ( fTreatWindows98As95 )
	{
		fUseCriticalSections = fIsWindows98;
	}

	fEvent				 = NULL;
	fFileMapping		 = NULL;
	fpSharedInfo		 = NULL;

	if( pName == NULL ) // Creating a single-process optex
	{
		if( ! fUseCriticalSections )
		{
			fEvent = ::CreateEventA( NULL, false, false, NULL );
		}

		fpSharedInfo = new tSharedInfo;
		::ZeroMemory( fpSharedInfo, sizeof(*fpSharedInfo) );
	}
	else // Creating a cross-process optex
	{
		char name[100];

		name[0] = 0;
		::wsprintfA( name, unicode ? "%s%S" : "%s%s", "Optex_Event_", pName );
		fEvent = ::CreateEventA( NULL, false, false, name );

		name[0] = 0;
		::wsprintfA( name, unicode ? "%s%S" : "%s%s", "Optex_MMF_", pName );
		fFileMapping = ::CreateFileMappingA( INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, sizeof(*fpSharedInfo), name );
		fpSharedInfo = (tSharedInfo*) ::MapViewOfFile( fFileMapping, FILE_MAP_WRITE, 0, 0, 0 );
	}

	SetSpinCount( spinCount );

	// Windows 9x is slow at CreateEvent, so we use CriticalSections instead.
	if ( fUseCriticalSections )
	{
		::InitializeCriticalSection( &( fpSharedInfo->fCriticalSection ) );
	}
}

// MATCH-ONLY: never called; makes VC6 emit the constructor's common part above out of line.
struct fn_00429403_use : tOptex
{
	void fn_use( const void* pName ) { CommonConstructor( tThreadState::kIgnoreThreadObject, 0, false, pName ); }
};
#pragma inline_depth( 0 )
void fn_00429403_emit( fn_00429403_use* optex, const void* pName )
{
	optex->fn_use( pName );
}
#pragma inline_depth()
