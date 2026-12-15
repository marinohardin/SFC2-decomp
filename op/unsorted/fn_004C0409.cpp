// Unit:      unsorted/fn_004C0409.cpp
// Functions: 0x004c0409 to 0x004c07d8, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tDragBar.h"

#include "unsorted/tTurnRateBar.h"
#include "unsorted/tChargeRateBar.h"
#include "unsorted/tAmbientLightBar.h"

// HYPOTHESIS: slot 1 of a tValue<float> takes a float here (0x004c0409 pushes one), while
// 0x0043e642 passes an int to the same slot; this view gives it a float.
class fn_004c0409_value
{
public:
	virtual void vfunction1();
	virtual void vfunction2( float param_1 );	// slot 1
};

// FUNCTION: STARFLEETOP 0x004c0409
void tTurnRateBar::vfunction49()
{
	tDragBar::vfunction49();
	( (fn_004c0409_value *)&field_124 )->vfunction2( field_114 );
}

// FUNCTION: STARFLEETOP 0x004c04b8
void tChargeRateBar::vfunction49()
{
	tDragBar::vfunction49();
	( (fn_004c0409_value *)&field_148 )->vfunction2( field_114 );
}

extern float g_f0083e7ac;

// FUNCTION: STARFLEETOP 0x004c0689
void tAmbientLightBar::vfunction55( float value )
{
	tDragBar::vfunction55( value );
	g_f0083e7ac = value;
	( (fn_004c0409_value *)&field_148 )->vfunction2( value );
}

// FUNCTION: STARFLEETOP 0x004c07d8
tDragBar::tDragBar()
	: field_114( 0.0f ), field_118( 0.0f ), field_11c( 0.0f )
{
}
