// Unit:      unsorted/tNotifyWatchdog.cpp

#include "unsorted/tServerWatchdog.h"

#include <typeinfo.h>

#include "unsorted/fn_005ce1c5_owner.h"

// The class is in unsorted/tNotifyRelayS.cpp; the constructor needs only its typeid.
class tNotifyRelayS;

#include "unsorted/tNotifyWatchdog.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005ce510
void fn_005ce510()
{
	atexit( fn_004bd431 );
}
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
