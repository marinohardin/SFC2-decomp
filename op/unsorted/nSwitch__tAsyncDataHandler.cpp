// Unit:      unsorted/nSwitch__tAsyncDataHandler.cpp

#include "Switch/AsyncDataHandlerImpl.h"

// FUNCTION: STARFLEETOP 0x0071b530
nSwitch::tAsyncDataHandler::tAsyncDataHandler()
{
	field_b4 = new tImpl( this );
}

// FUNCTION: STARFLEETOP 0x0071b5a0
// FUNCTION: STARFLEETOP 0x0071b5c0
nSwitch::tAsyncDataHandler::~tAsyncDataHandler()
{
	delete field_b4;
}

// FUNCTION: STARFLEETOP 0x0071b620
void nSwitch::tAsyncDataHandler::fn_0071b620( int32u arg, tCallback<tAsyncProcedure**>* callback )
{
	field_b4->fn_slot1( arg, callback );
}

// FUNCTION: STARFLEETOP 0x0071b640
void nSwitch::tAsyncDataHandler::fn_slot5( int32u arg1, int32u arg2 )
{
	field_b4->fn_slot2( arg1, arg2 );
}

// FUNCTION: STARFLEETOP 0x0071b660
void nSwitch::tAsyncDataHandler::fn_0071b660( int32u arg )
{
	field_b4->fn_slot3( arg );
}
