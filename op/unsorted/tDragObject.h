//	tDragObject.h: name from the RTTI; original file unknown.
// A unit that includes this defines TCONTROL_SLOT46_TAKES_POINT first (see tControl.h).

#ifndef tDragObject_h
#define tDragObject_h 1

#include "unsorted/tControl.h"

// HYPOTHESIS: tDragObject (RTTI), the base of tSliderThumb and tNavRect, whose vftables both hold
// 0x00687950 and 0x00687920 in slots 43 and 44.
class tDragObject : public tControl
{
public:
	// HYPOTHESIS: 0x00687910 is tDragObject's slot 31, from where it lies among its members.
	virtual bool vfunction31( c_tListBox_Base_Event *event );
	virtual void vfunction44( tPoint pt );
	virtual void vfunction45( tPoint pt );
	virtual void vfunction46( tPoint pt );
	virtual tRect vfunction48();
	virtual void vfunction49( int which );

	tPoint field_e4;	// HYPOTHESIS: the position when the drag began
	tPoint field_e8;	// HYPOTHESIS: the point the drag began at
};

#endif	// tDragObject_h
