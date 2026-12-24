// Unit:      unsorted/tNotifyWatchdog.cpp

#include "unsorted/fn_005ce1c5_owner.h"

// Name from the exe's RTTI. Only what the deleting destructor needs is declared.
class tNotifyWatchdog
{
public:
	virtual ~tNotifyWatchdog();
	tNotifyWatchdog* scalar_deleting_destructor( unsigned char flags );
	// HYPOTHESIS: vtable slot 3, which makes the object; declared non-virtual, as only its
	// bytes are evidence.
	fn_005ce1c5_owner *fn_005ce60d();
};

// FUNCTION: STARFLEETOP 0x005ce5e6
tNotifyWatchdog* tNotifyWatchdog::scalar_deleting_destructor( unsigned char flags )
{
	this->tNotifyWatchdog::~tNotifyWatchdog();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x005ce60d
fn_005ce1c5_owner *tNotifyWatchdog::fn_005ce60d()
{
	return new fn_005ce1c5_owner;
}
