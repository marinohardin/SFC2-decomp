// tSFCPushBtn: the game's push button (unsorted/tSFCPushBtn.h).

#include "unsorted/tControl.h"
#include "unsorted/tSFCPushBtn.h"

// The implicit destructor is compiled here, with the vtable the constructor (0x004c9f5a,
// unclaimed) refers to.
tSFCPushBtn::tSFCPushBtn()
{
}

// FUNCTION: STARFLEETOP 0x004ca006 ??1tSFCPushBtn@@UAE@XZ

// FUNCTION: STARFLEETOP 0x004cc7d1
void tSFCPushBtn::vfunction8( const tRect *area )
{
	tObjBase::vfunction8( area );
	// MATCH-ONLY: the cast; RTTI makes tButton a tControl, but tValueBtn.h declares it on
	// tVisObject, so the state at +0x70 is reached through tControl.
	field_178.fn_004cca05( field_14, area, &field_34, ((tControl *)(tVisObject *)this)->field_70 );
}
