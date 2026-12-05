// Unit:      unsorted/tCaptureGauge.cpp
// Functions: 0x004ca3da to 0x004ca522, 7 in op/UNITS.tsv
// Evidence:  class (RTTI: tCaptureGauge is a tMultiStateText, tPushToggle, tValueBtn; vftable
// 0x007a4e40, and a second one, 0x007a4e34, for the tVisNotifiee part at +0x110; original file
// unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tValueBtn.h"

// HYPOTHESIS: only what tCaptureGauge's constructor needs; the members from 0x17c to 0x184 may
// belong to tPushToggle or to tMultiStateText.
class tPushToggle : public tValueBtn
{
public:
	tPushToggle();

	unsigned char field_17c[ 0x184 - 0x17c ];
};

// HYPOTHESIS: the RTTI puts tMultiStateText between tPushToggle and tCaptureGauge. It is declared
// only inside tFleetEntry.cpp, so tCaptureGauge is declared on tPushToggle and holds the member at
// +0x184 itself, though tMultiStateText's inline constructor may be what clears it.
class tCaptureGauge : public tPushToggle
{
public:
	tCaptureGauge();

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
