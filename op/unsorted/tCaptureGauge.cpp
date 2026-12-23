// Unit:      unsorted/tCaptureGauge.cpp
// Functions: 0x004ca3da to 0x004ca522, 7 in op/UNITS.tsv
// Evidence:  class (RTTI: tCaptureGauge is a tMultiStateText, tPushToggle, tValueBtn; vftable
// 0x007a4e40, and a second one, 0x007a4e34, for the tVisNotifiee part at +0x110; original file
// unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tValueBtn.h"
#include "unsorted/tPushToggle.h"
// tPushToggle is in unsorted/tPushToggle.h (its factory 0x004c8f19 allocates 0x184 bytes, so
// the members to 0x184 are its own); empty lines keep the line numbers.
#include "unsorted/tShadowBase.h"	// tValueCaptureStat







// HYPOTHESIS: the RTTI puts tMultiStateText between tPushToggle and tCaptureGauge. It is declared
// only inside tFleetEntry.cpp, so tCaptureGauge is declared on tPushToggle and holds the member at
// +0x184 itself, though tMultiStateText's inline constructor may be what clears it.
class tCaptureGauge : public tPushToggle
{
public:
	tCaptureGauge();
	virtual void vfunction1( long param_1 );
	// HYPOTHESIS: three setters for the stat's values, not yet rebuilt.
	void fn_004ca4b3( long param_1 );
	void fn_004ca4e7( long param_1 );
	void fn_004ca4ff( float param_1 );
	int field_184;
	int field_188;
	int field_18c;
	float field_190;
};

// FUNCTION: STARFLEETOP 0x004ca3da
tCaptureGauge::tCaptureGauge()
{
	field_184 = 0;
	field_188 = field_18c = 0x1a;
	field_190 = 0.0f;
}

// FUNCTION: STARFLEETOP 0x004ca430
void tCaptureGauge::vfunction1( long param_1 )
{
	switch ( param_1 )
	{
	case 2:
		vfunction15( 1 );
		break;
	case 1:
		vfunction15( 0 );
		// falls through
	case 3:
		{
			tValueCaptureStat *stat = dynamic_cast<tValueCaptureStat *>( field_0x4 );
			if ( stat )
			{
				fn_004ca4b3( stat->m18.m00 );
				fn_004ca4e7( stat->m18.m04 );
				fn_004ca4ff( stat->m18.m08 );
			}
		}
		break;
	}
}
