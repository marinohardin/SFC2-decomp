// Unit:      unsorted/fn_0071B000.cpp

#include "Switch/AsyncDataHandlerImpl.h"
#include "Common/Exceptions/Validate.h"

// MATCH-ONLY: defined ahead of 0x0071b4b0 and of Common/Thread/ThreadPool.h: with that header read
// first, VC6 stops without a message on the exception object here.
// FUNCTION: STARFLEETOP 0x0071b4d0
void nSwitch::tAsyncDataHandler::tImpl::fn_0071b4d0( int32 id )
{
	tObject_007197c0* procedure = fn_0071b2e0( (int16)id );
	// MATCH-ONLY: validate( pProcedure ), written out for the original's path and line
	if( !(procedure) )
	{
		nException::tValidationFailed failed( "pProcedure", "F:\\Projects\\Taldren\\Projects\\Switch\\AsyncDataHandler.cpp", 534 );
		failed.ReportException();
	}
	else
		fn_0071afa0( procedure );
}

#include "Common/Thread/ThreadPool.h"

// FUNCTION: STARFLEETOP 0x0071b4b0
void nSwitch::tAsyncDataHandler::tImpl::fn_slot3( int16 id )
{
	tThreadPool::Instance()->QueueWorkItem( field_50, id );
}
