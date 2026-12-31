// Common/Thread/ThreadEvent.cpp

#include "Common/Thread/ThreadEvent.h"
#include "Common/Exceptions/Validate.h"

extern "C" __declspec(dllimport) int __stdcall CloseHandle( void* );
extern "C" __declspec(dllimport) void* __stdcall CreateEventA( void*, int, int, const char* );

// FUNCTION: STARFLEETOP 0x0070e450
tThreadEvent::tThreadEvent( bool initialState, bool manualReset, const std::string& name, tThreadState::eUse use )
	: fHandleToEvent( NULL )
	, fUse( use )
{
	if( fUse )
	{
		fHandleToEvent = CreateEventA( NULL, manualReset, initialState, name.c_str() );

		// validate( fHandleToEvent ), with the original's file and line.
		if( !(fHandleToEvent) )
		{
			nException::tValidationFailed failed( "fHandleToEvent", "F:\\Projects\\Taldren\\Projects\\Common\\Thread\\ThreadEvent.cpp", 37 );
			failed.ReportException();
		}
	}
}

// FUNCTION: STARFLEETOP 0x0070e4e0
// FUNCTION: STARFLEETOP 0x0070e500
tThreadEvent::~tThreadEvent()
{
	if( fUse )
	{
		CloseHandle( fHandleToEvent );
	}
}
