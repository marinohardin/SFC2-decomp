// Unit:      unsorted/fn_004C0409.cpp
// Functions: 0x004c0409 to 0x004c07d8, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tDragBar.h"

#include "unsorted/tTurnRateBar.h"
#include "unsorted/tChargeRateBar.h"
#include "unsorted/tAmbientLightBar.h"
#include "unsorted/tNetMsg_kSetTurningAndFiringSpeed.h"
#include "unsorted/tNetControl.h"
#include "unsorted/fn_0090bed8_type.h"
#include "unsorted/tAICaptain.h"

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

// HYPOTHESIS: the message's two fields are floats (the original copies them without __ftol).
// 0x00518603 is tAIECMOfficer's slot, called with ecx = 0x0090bed8 as its tExtraEnergyRequest.
// FUNCTION: STARFLEETOP 0x004c042c
void tTurnRateBar::vfunction55( float value )
{
	float old = field_114;
	vfunction51( value );
	if ( field_114 != old && field_0x4 != 0 )
	{
		tNetMsg_kSetTurningAndFiringSpeed msg;
		msg.field_0x4 = field_114;
		msg.field_0x8 = ( (tAIECMOfficer *)( (char *)&g_0090bed8 - 0x14 ) )->tAIECMOfficer::vfunction3_for_tExtraEnergyRequest();
		gNetControl.mQueueMsg( &msg, 0x20, -1, 0.0 );
		( (fn_004c0409_value *)&field_124 )->vfunction2( field_114 );
	}
}

// FUNCTION: STARFLEETOP 0x004c04b8
void tChargeRateBar::vfunction49()
{
	tDragBar::vfunction49();
	( (fn_004c0409_value *)&field_148 )->vfunction2( field_114 );
}

// HYPOTHESIS: 0x0051bc19 (tAITractorOfficer's slot) is called directly with ecx = 0x0090bed8,
// the global taken as the officer's tExtraEnergyRequest part.
// FUNCTION: STARFLEETOP 0x004c04db
void tChargeRateBar::vfunction55( float value )
{
	float old = field_114;
	vfunction51( value );
	if ( field_114 != old && field_0x4 != 0 )
	{
		tNetMsg_kSetTurningAndFiringSpeed msg;
		msg.field_0x4 = ( (tAITractorOfficer *)( (char *)&g_0090bed8 - 0x14 ) )->tAITractorOfficer::vfunction6_for_tExtraEnergyRequest();
		msg.field_0x8 = field_114;
		gNetControl.mQueueMsg( &msg, 0x20, -1, 0.0 );
		( (fn_004c0409_value *)&field_148 )->vfunction2( field_114 );
	}
}

// HYPOTHESIS: tMusicVolBar's step value (its destructor uses it); name and owner not known.
// FUNCTION: STARFLEETOP 0x004c0571
tMinMaxFloat g_00925050;

// HYPOTHESIS: tSoundVolBar's step value (its destructor uses it); name and owner not known.
// FUNCTION: STARFLEETOP 0x004c0602
tMinMaxFloat g_00925078;

extern float g_f0083e7ac;

// FUNCTION: STARFLEETOP 0x004c0689
void tAmbientLightBar::vfunction55( float value )
{
	tDragBar::vfunction55( value );
	g_f0083e7ac = value;
	( (fn_004c0409_value *)&field_148 )->vfunction2( value );
}

// HYPOTHESIS: tVoiceVolBar's step value, by its place between that class's functions.
// FUNCTION: STARFLEETOP 0x004c06c3
tMinMaxFloat g_00925028;

// HYPOTHESIS: tScrollSpeedBar's step value (its destructor uses it); name and owner not known.
// FUNCTION: STARFLEETOP 0x004c0729
tMinMaxFloat g_00925000;

// FUNCTION: STARFLEETOP 0x004c07d8
tDragBar::tDragBar()
	: field_114( 0.0f ), field_118( 0.0f ), field_11c( 0.0f )
{
}
