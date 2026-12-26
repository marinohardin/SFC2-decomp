//	tMultiStateText.h: tMultiStateText, the base of tCaptureGauge and tNonSelectableBtn.
// Evidence:  class (RTTI: tMultiStateText is a tPushToggle; vftable 0x007a42fc, and 0x007a42f0 for the
// tVisNotifiee part at +0x110; original file unknown)

#ifndef tMultiStateText_h
#define tMultiStateText_h 1

#include "unsorted/tPushToggle.h"

// The factory 0x004c9677 allocates 0x184 bytes, tPushToggle's size, and expands a constructor that
// adds only the vftables; it is claimed with a stand-in, fn_004c9677_object, for this class.
// Slots 38 and 46 (0x004c96dd, 0x004c96d8) also differ from tPushToggle's, which tPushToggle.h does
// not declare as virtual.
class tMultiStateText : public tPushToggle
{
public:
	// Inline: tCaptureGauge's destructor (0x004c96e2) expands it, and the two bodies are one by folding;
	// so are the deleting forms (0x004ca414).
	virtual ~tMultiStateText() {}
	virtual void vfunction42();	// 0x004c96c2, a body shared with tValueBtn's
	virtual void vfunction43( tPoint pt );	// 0x00401038, the shared body that only returns
};

typedef char tMultiStateText_size_is_0x184[ sizeof( tMultiStateText ) == 0x184 ? 1 : -1 ];

#endif	// tMultiStateText_h
