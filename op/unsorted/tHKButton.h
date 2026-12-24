//	tHKButton.h: tHKButton (RTTI; original file unknown).

#ifndef tHKButton_h
#define tHKButton_h 1

#include "unsorted/tPushToggle.h"

// tHKButton: a push button of the hot key panel (RTTI: a tPushBtn; type descriptor 0x00854fb8,
// vftables 0x007a53a4 and 0x007a5398). Object size 0x17c: 0x004ccdc0 allocates it and holds the
// constructor inline. Its overrides 0x004ccb97 (slot 42 of 0x007a53a4) and 0x004c8e81 (slot 1 of
// 0x007a5398) are not recovered, so they are not declared.
class tHKButton : public tPushBtn
{
public:
	tHKButton() : field_178( 0 ) {}

	int field_178;	// HYPOTHESIS: the type; the constructor clears it
};

typedef char tHKButton_size_is_0x17c[ sizeof( tHKButton ) == 0x17c ? 1 : -1 ];

#endif	// tHKButton_h
