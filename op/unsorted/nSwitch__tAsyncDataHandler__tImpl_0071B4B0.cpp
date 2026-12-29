// Unit:      unsorted/nSwitch__tAsyncDataHandler__tImpl_0071B4B0.cpp

#include "Common/Thread/ThreadPool.h"
#include "Switch/AsyncDataHandlerImpl.h"

// FUNCTION: STARFLEETOP 0x0071b4b0
void nSwitch::tAsyncDataHandler::tImpl::fn_slot3( int16 id )
{
	tThreadPool::Instance()->QueueWorkItem( field_50, id );
}
