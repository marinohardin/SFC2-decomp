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
#include "unsorted/tListBox_Base.h"	// g_00c69100, tSurface






#include "unsorted/tCaptureGauge.h"


















// FUNCTION: STARFLEETOP 0x004ca3da
tCaptureGauge::tCaptureGauge()
{
	field_184 = 0;
	field_188 = field_18c = 0x1a;
	field_190 = 0.0f;
}

// FUNCTION: STARFLEETOP 0x004ca414 ??_GtCaptureGauge@@UAEPAXI@Z

// The implicit destructor.
// FUNCTION: STARFLEETOP 0x004c96e2 ??1tCaptureGauge@@UAE@XZ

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

// FUNCTION: STARFLEETOP 0x004ca4b3
void tCaptureGauge::fn_004ca4b3( long param_1 )
{
	if ( param_1 != field_188 )
	{
		field_188 = param_1;
		if ( param_1 == 0x1a )
			vfunction21( 0 );
		else
			vfunction21( param_1 + 1 );
		fn_0045f4c2();
	}
}

// FUNCTION: STARFLEETOP 0x004ca4e7
void tCaptureGauge::fn_004ca4e7( long param_1 )
{
	if ( param_1 != field_18c )
	{
		field_18c = param_1;
		fn_0045f4c2();
	}
}

// FUNCTION: STARFLEETOP 0x004ca4ff
void tCaptureGauge::fn_004ca4ff( float param_1 )
{
	if ( param_1 != field_190 )
	{
		field_190 = param_1;
		fn_0045f4c2();
	}
}

// FUNCTION: STARFLEETOP 0x004ca522
void tCaptureGauge::vfunction8( const tRect *area )
{
	if ( field_14 == 0 || area == 0 )
		return;

	tObjBase::vfunction8( area );

	if ( field_184 == 0 )
	{
		// HYPOTHESIS: the image's id is the first of the sprite control's vector at +0x14c.
		field_184 = g_00c69100.fn_00677380( (int)(*(std::vector< void * > *)&field_144.field_08)[ 0 ] );
		if ( field_184 == 0 )
			return;
	}

	if ( field_190 > 0.0f )
	{
		tRect r( field_34 );
		float share = field_190;
		r.left = r.right - field_34.mWidth() * share;
		r.mClip( area );
		field_14->fn_00675280( field_184, field_3C.x, field_3C.y, &r, 0, 1 );
	}
}

// The adjustor thunk of the deleting destructor, in the second base's vftable.
// FUNCTION: STARFLEETOP 0x004cace6 ??_EtCaptureGauge@@WBBA@AEPAXI@Z
