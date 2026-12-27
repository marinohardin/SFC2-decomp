// Unit:      unsorted/tNotifyWatchdog.cpp

#include "unsorted/tServerWatchdog.h"

#include <typeinfo.h>

#include "unsorted/fn_005ce1c5_owner.h"

// The class is in unsorted/tNotifyRelayS.cpp; the constructor needs only its typeid.
class tNotifyRelayS;

#include "unsorted/tNotifyWatchdog.h"











// The class is in the header above; empty lines keep the line numbers.

// FUNCTION: STARFLEETOP 0x005ce51c
tNotifyWatchdog::tNotifyWatchdog()
	: tServerWatchdog( "NotifyServer", typeid( tNotifyRelayS ) )
{
}

// FUNCTION: STARFLEETOP 0x005ce5e6
tNotifyWatchdog* tNotifyWatchdog::scalar_deleting_destructor( unsigned char flags )
{
	this->tNotifyWatchdog::~tNotifyWatchdog();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x005ce602
tNotifyWatchdog::~tNotifyWatchdog()
{
}

// FUNCTION: STARFLEETOP 0x005ce60d
fn_005ce1c5_owner *tNotifyWatchdog::fn_005ce60d()
{
	return new fn_005ce1c5_owner;
}
