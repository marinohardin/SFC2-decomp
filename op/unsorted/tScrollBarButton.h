//	tScrollBarButton.h: tScrollBarButton, the arrow button that steps a scroll bar or a slider.
// Evidence:  class (symbol table: constructor 0x004c7ca6, vfunction44 0x004c806d, vfunction45
// 0x004c80a1; original file unknown)

#ifndef tScrollBarButton_h
#define tScrollBarButton_h 1

#include "unsorted/tPushToggle.h"
#include "unsorted/tScrollBar.h"
#include "unsorted/tSlider.h"

// The constructor (0x004c7ca6) builds tPushBtn and sets the members below; 0x004c7b45 reads
// them at the same offsets.
class tScrollBarButton : public tPushBtn
{
public:
	tScrollBarButton();
	virtual void vfunction39();
	virtual void vfunction43( tPoint pt );
	virtual void vfunction44( tPoint pt );
	virtual void vfunction45( tPoint pt );
	virtual void vfunction47();

	unsigned char field_178;	// HYPOTHESIS: set for the button that steps backwards
	int field_17C;
	unsigned long field_180;	// a millisecond clock reading (0x00672870)
	tScrollBar *field_184;
	tSlider *field_188;
	int field_18C;	// HYPOTHESIS: the number of tries left to find the control
};

typedef char tScrollBarButton_size_is_0x190[ sizeof( tScrollBarButton ) == 0x190 ? 1 : -1 ];

#endif
