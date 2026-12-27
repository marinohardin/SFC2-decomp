//	tCaptureGauge.h: tCaptureGauge (name from RTTI).

#ifndef tCaptureGauge_h
#define tCaptureGauge_h 1

#include "unsorted/tValueBtn.h"
#include "unsorted/tMultiStateText.h"
#include "unsorted/tShadowBase.h"
#include "unsorted/tListBox_Base.h"

// The RTTI puts tMultiStateText between tPushToggle and tCaptureGauge; it adds no size.
class tCaptureGauge : public tMultiStateText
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
