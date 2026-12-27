//	tQuickChargeBtn.h: tQuickChargeBtn, the button that switches quick charging.
// Evidence:  class (RTTI: tQuickChargeBtn is a tValueBtn; vftable 0x007a3fb8, and 0x007a3fac for the
// tVisNotifiee part at +0x110; original file unknown)

#ifndef tQuickChargeBtn_h
#define tQuickChargeBtn_h 1

#include "unsorted/tValueBtn.h"

// The factory 0x004c8ead allocates 0x17c bytes, tValueBtn's size, and expands a constructor that
// adds only the vftables. No destructor is declared: slot 3 (0x004ca357) is a body the linker
// shares with tTallyButton, which stores no vftable of this class.
class tQuickChargeBtn : public tValueBtn
{
public:
	// 0x004c8ef3, slot 42 (ret 4): passes the opposite of the flag at 0x009254f4 to 0x004c8f07.
	virtual void vfunction43( tPoint pt );
};

typedef char tQuickChargeBtn_size_is_0x17c[ sizeof( tQuickChargeBtn ) == 0x17c ? 1 : -1 ];

#endif	// tQuickChargeBtn_h
