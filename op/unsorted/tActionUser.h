//	tActionUser.h: tActionUser, the second base of the push buttons.
// Evidence:  class (RTTI: vftable 0x007a3ee0, derives from tVisNotifiee; original file unknown). It
// adds no data: tPushBtn's own member starts at +0x140, after this part at +0x110.

#ifndef tActionUser_h
#define tActionUser_h 1

#include "unsorted/tFleetEntry.h"	// tVisNotifiee

class tActionUser : public tVisNotifiee
{
public:
	// 0x00687060, inlined in tPushBtnBase's (0x004c7d36). The unit of the out-of-line copy
	// defines TACTIONUSER_OUT_OF_LINE_CONSTRUCTOR and gives the body.
#ifdef TACTIONUSER_OUT_OF_LINE_CONSTRUCTOR
	tActionUser();
#else
	tActionUser() {}
#endif
	// No destructor is declared: 0x004c7d96 and tPushBtnBase's (0x004c7db7) call tVisNotifiee's.
};

typedef char tActionUser_size_is_0x30[ sizeof( tActionUser ) == 0x30 ? 1 : -1 ];

#endif	// tActionUser_h
