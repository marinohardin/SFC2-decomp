// Unit:      unsorted/tGauge.cpp
// Functions: 0x004c3ffe to 0x004c4347, 7 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tButtonAsset.h"
#include "unsorted/tGauge.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tSurface.h"
#include "unsorted/tValueBase.h"

extern float g_007a166c;

// MATCH-ONLY: the compare 0x004c40f4 expands, with its tolerance.
inline bool fn_nearlyEqual( const float &a, float b, float tolerance )
{
	return a + tolerance > b && a - tolerance < b;
}

// FUNCTION: STARFLEETOP 0x004c3e89
tGauge::tGauge()
{
	field_94 = 0.0f;
	field_98 = 0.0f;
	field_9c = 0.0f;
	field_a4 = 0;
	field_a0 = 0;
	field_a8 = 0x80037000;
}

// FUNCTION: STARFLEETOP 0x004c3ffe
void tGauge::vfunction1( long param_1 )
{
	static tObject_0040ce21 marker( "measuring..." );
	switch ( param_1 )
	{
	case 1:
		vfunction15( false );
		vfunction42();
		break;
	case 2:
		vfunction41( 0.0f );
		fn_004c40f4( 0.0f );
		vfunction15( true );
		break;
	case 3:
		vfunction42();
		break;
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004c4087 _$E3

// FUNCTION: STARFLEETOP 0x004c4088
void tGauge::vfunction42()
{
	tMinMaxFloat *value = dynamic_cast< tMinMaxFloat * >( field_0x4 );
	if ( value )
	{
		fn_004c4162( value->get_m20() );
		fn_004c40f4( value->get_m1c() );
		vfunction41( *value );
	}
	unsigned char &changed = field_a0;
	if ( changed )
	{
		fn_0045f4c2();
		changed = 0;
	}
}

// FUNCTION: STARFLEETOP 0x004c40f4
void tGauge::fn_004c40f4( float f )
{
	const float &low = field_98;
	if ( f < low )
		f = low;
	if ( !fn_nearlyEqual( field_9c, f, 1e-06f ) )
	{
		field_9c = f;
		field_a0 = 1;
		if ( f < field_94 )
			vfunction41( f );
	}
}

// FUNCTION: STARFLEETOP 0x004c4162
void tGauge::fn_004c4162( float f )
{
	const float &high = field_9c;
	if ( f > high )
		f = high;
	if ( !fn_nearlyEqual( field_98, f, 1e-06f ) )
	{
		field_98 = f;
		field_a0 = 1;
		if ( f > field_94 )
			vfunction41( f );
	}
}

// FUNCTION: STARFLEETOP 0x004c41d0
void tGauge::vfunction41( float f )
{
	const float &low = field_98;
	if ( f < low )
		f = low;
	const float &high = field_9c;
	if ( f > high )
		f = high;
	if ( !fn_nearlyEqual( field_94, f, 1e-06f ) )
	{
		field_94 = f;
		field_a0 = 1;
	}
}

// FUNCTION: STARFLEETOP 0x004c423c
void tGauge::vfunction8( const tRect *area )
{
	tSurface *surface = field_14;
	if ( surface && area )
	{
		tRect r( field_34 );
		float range = field_9c - field_98;
		float fraction;
		if ( range < g_007a166c )
			fraction = 0.0f;
		else
			fraction = ( field_94 - field_98 ) / range;

		if ( field_a1 )
			r.right = (short)( r.left + field_a4 * fraction );
		else
			r.top = (short)( r.bottom - field_a4 * fraction );

		r.mClip( area );

		// HYPOTHESIS: +0x4c is the image the surface draws, as in tTransporterGauge's +0x188.
		if ( field_4C )
			surface->fn_00675280( (c_tScrollBar_FieldA8 *)field_4C, field_3C.x, field_3C.y, &r, 0, 1 );
		else
			surface->fn_00675470( (unsigned short)( ( field_a8 & 0x80000000 ) ? field_a8 : ( field_a8 & 0xff ) ),
				&r, 0, 1, 0 );
	}
}

// FUNCTION: STARFLEETOP 0x004c4347
void tGauge::vfunction37( tAsset *asset )
{
	tString *name;
	tPushBtnAsset *btn = dynamic_cast< tPushBtnAsset * >( asset );
	if ( btn )
	{
		// HYPOTHESIS: the first of the button's images.
		fn_006849d0( (int)(*(std::vector<void*> *)&btn->field_118.field_08)[ 0 ] );
		field_48 = btn->field_04;
		// HYPOTHESIS: the asset's second text, the name of the notifier to join.
		name = (tString *)&btn->field_B0[ 0xec - 0xb0 ];
	}
	else
	{
		field_48 = asset->field_04;
		tGenericRectAsset *rect = dynamic_cast< tGenericRectAsset * >( asset );
		if ( !rect )
			return;
		field_34.mSet( 0, 0, rect->field_5C, rect->field_5E );
		name = &rect->field_60;
	}
	if ( name->mStrLen() )
	{
		m08 = *name;
		fn_Rejoin();
	}

	if ( field_34.mWidth() > field_34.mHeight() )
	{
		field_a1 = 1;
		field_a4 = field_34.mWidth();
	}
	else
	{
		field_a1 = 0;
		field_a4 = field_34.mHeight();
	}
}
