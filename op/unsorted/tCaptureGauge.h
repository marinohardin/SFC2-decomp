//	tCaptureGauge.h: tCaptureGauge (name from RTTI).

#ifndef tCaptureGauge_h
#define tCaptureGauge_h 1

#include "unsorted/tValueBtn.h"
#include "unsorted/tPushToggle.h"
#include "unsorted/tShadowBase.h"
#include "unsorted/tListBox_Base.h"

// HYPOTHESIS: the RTTI puts tMultiStateText (unsorted/tMultiStateText.h) between tPushToggle and
// tCaptureGauge. It adds no size, so tCaptureGauge is declared on tPushToggle and holds the member at
// +0x184 itself, though tMultiStateText's inline constructor may be what clears it.
class tCaptureGauge : public tPushToggle
{
public:
	tCaptureGauge();
	virtual void vfunction1( long param_1 );
	virtual void vfunction8( const tRect *area );
	// HYPOTHESIS: three setters for the stat's values, not yet rebuilt.
	void fn_004ca4b3( long param_1 );
	void fn_004ca4e7( long param_1 );
	void fn_004ca4ff( float param_1 );
	c_tScrollBar_FieldA8 *field_184;
	int field_188;
	int field_18c;
	float field_190;
};

#endif	// tCaptureGauge_h
