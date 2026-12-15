//	tMultiMaulerPanel.h: tMultiMaulerPanel, the area 6 panel of several maulers.
// Evidence:  class (RTTI .?AVtMultiMaulerPanel@@, parent tMultiplePanel, vtable 0x007a0374;
//            original file unknown)

#ifndef tMultiMaulerPanel_h
#define tMultiMaulerPanel_h 1

#include "unsorted/tMultiplePanel.h"

// No member of its own: every multiple panel is allocated with 0x14 bytes (tMultiplePanel.h).
// Slot 0 is the deleting destructor the linker shares with tMultiPhaserAPanel (0x0049370a);
// slot 6 keeps tArea6Panel's empty body.
class tMultiMaulerPanel : public tMultiplePanel
{
public:
	// Slot 4 (0x004953b6): on message 0x100b4, applies the MaulerRadio choice (1 or 2) to
	// every mauler.
	virtual void vfunction5( int *p );
	// Slot 7 (0x00495348): names the panel and sets the radio from the weapons' state.
	virtual void vfunction8();
	// Slot 8 (0x00495498): tMultiplePanel's next weapon whose slot 12 is 0x18, at most 101 tries.
	virtual tBaseWeapon *vfunction9( int n );
};

typedef char tMultiMaulerPanel_size_is_0x14[ sizeof( tMultiMaulerPanel ) == 0x14 ? 1 : -1 ];

#endif // tMultiMaulerPanel_h
