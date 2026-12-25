//	tTransporterGauge.h: tTransporterGauge, the transporter gauge of the ship panel.
// Evidence:  class (RTTI: tTransporterGauge is a tValueBtn; type descriptor 0x00854080, vftables
// 0x007a36a4 and 0x007a3698 for the part at +0x110; original file unknown)

#ifndef tTransporterGauge_h
#define tTransporterGauge_h 1

#include "unsorted/tValueBtn.h"

// The constructor (0x004c4a1a) runs tValueBtn's (0x004c178f), clears +0x188 and stores both
// vftables; the destructor (0x004c4a59) stores them and jumps to tValueBtn's (0x004c18a1).
// Object size 0x18c (the last member's end).
class tTransporterGauge : public tValueBtn
{
public:
	tTransporterGauge();	// 0x004c4a1a
	virtual ~tTransporterGauge();	// 0x004c4a59; the deleting form is 0x004c4a3d
	// 0x004c4a6e (ret 4): tObjBase's slot 7 (0x0067d040) with the area; with a state, a surface
	// and field_188, draws field_188 into the rectangle at +0x34 cut to the share of field_184 in
	// field_180 (0x0067d280).
	virtual void vfunction8( const tRect *area );
	// 0x004c4b2a, slot 0 of the tNotifiee part at +0x110: the transporter's value was set, changed
	// or cleared.
	virtual void vfunction1( long param_1 );
	virtual void vfunction48( float value );	// 0x004c4c07: stores field_180 when it changes
	virtual void vfunction49( float value );	// 0x004c4c2a: stores field_184 when it changes

	float field_17c;	// HYPOTHESIS: a scale; 0x004c4a6e multiplies by it
	float field_180;	// HYPOTHESIS: the maximum
	float field_184;	// HYPOTHESIS: the value
	// HYPOTHESIS: the image drawn; the constructor clears it and 0x004c4a6e passes it to
	// tSurface::fn_00675280 as its image.
	c_tScrollBar_FieldA8 *field_188;
};

typedef char tTransporterGauge_size_is_0x18c[ sizeof( tTransporterGauge ) == 0x18c ? 1 : -1 ];

#endif	// tTransporterGauge_h
