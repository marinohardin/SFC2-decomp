//	tMultiHeavyDisruptorPanel.h: tMultiHeavyDisruptorPanel, the area 6 panel of several heavy
//	disruptors.
// Evidence:  class (RTTI .?AVtMultiHeavyDisruptorPanel@@, parent tMultiplePanel, vtable 0x007a04dc;
//            original file unknown)

#ifndef tMultiHeavyDisruptorPanel_h
#define tMultiHeavyDisruptorPanel_h 1

#include "unsorted/tMultiplePanel.h"

// No member of its own: every multiple panel is allocated with 0x14 bytes (tMultiplePanel.h).
// Slot 0 is the deleting destructor the linker shares with tMultiPhaserAPanel (0x0049370a).
class tMultiHeavyDisruptorPanel : public tMultiplePanel
{
public:
	// Slot 4 (0x00494cb4): on message 0x100af, applies the DisruptHRadio choice (1, 2 or 3) to
	// every heavy disruptor.
	virtual void vfunction5( int *p );
	// Slot 6 (0x00494c90): the three A6_DisruptorH_Gauge items.
	virtual void vfunction7();
	// Slot 7 (0x00494bc4): names the panel and sets the radio from the weapons' state.
	virtual void vfunction8();
	// Slot 8 (0x00494c5e): tMultiplePanel's next weapon, skipping those whose slot 12 is not 8.
	virtual tBaseWeapon *vfunction9( int n );
};

typedef char tMultiHeavyDisruptorPanel_size_is_0x14[ sizeof( tMultiHeavyDisruptorPanel ) == 0x14 ? 1 : -1 ];

#endif // tMultiHeavyDisruptorPanel_h
