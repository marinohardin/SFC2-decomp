//	tMultiStateSel.h: tMultiStateSel, a value button with several states and a selected flag.
// Evidence:  class (RTTI: tMultiStateSel is a tValueBtn; type descriptor 0x008539c8, vftables
// 0x007a43c8 and 0x007a43bc for the part at +0x110; original file unknown)

#ifndef tMultiStateSel_h
#define tMultiStateSel_h 1

#include "unsorted/tValueBtn.h"

// The destructor (0x004c9768) stores both vftables and jumps to tValueBtn's (0x004c18a1).
// Object size 0x184: 0x004c96f7 allocates it and holds the constructor inline.
class tMultiStateSel : public tValueBtn
{
public:
	tMultiStateSel() : field_17c( false ) {}
	virtual ~tMultiStateSel();	// 0x004c9768; the deleting form is 0x004c974c
	// 0x004c980d (ret 4): flips field_17c, sets the state at +0x70 to field_180 (plus 1 when
	// selected), calls slot 41 and 0x0045f4c2.
	virtual void vfunction43( tPoint pt );
	// 0x004c977d: the notification of the tVisNotifiee part (this at +0x110): on 2 and 1 it
	// calls slot 14 with 1 or 0; on 1 and 3 it reads the value of the notifier at +0x114 (a
	// tValue<long>), stores twice it in field_180 and the state as vfunction43.
	virtual void vfunction1( long param_1 );

	// 0x004c9848 (ret 4): HYPOTHESIS: selects or clears the button.
	void fn_004c9848( bool selected );

	bool field_17c;	// selected
	int field_180;	// the state for the value (twice the value)
};

typedef char tMultiStateSel_size_is_0x184[ sizeof( tMultiStateSel ) == 0x184 ? 1 : -1 ];

#endif	// tMultiStateSel_h
