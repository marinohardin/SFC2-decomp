#define tvectormath_spark_members
#define tView3DExt_typed_members   // MATCH-ONLY: points and lights with constructors (tView3DExt.h)
#include <math.h>
#include "unsorted/tView3DExt.h"

// FUNCTION: STARFLEETOP 0x006a9540
void tView3DExt::mInitExt()
{
	mAssertVtxCache( 0x150 );
	field_0x554 = 0;
	field_0x558 = NULL;
	mSetWinding( 7 );
	mSetCullMode( 1 );
	mSetShadeMode( 5 );
	field_0x1ed0 = 1;
	mSetGlobalBlend( 1.0f );
	mEnableGlobalBlend( false );
	tPoint3 v( 1.0f, 0.0f, 10.0f );
	mSetLightPosition( v );
	field_0x1eb8 = true;
	field_0x1edc = NULL;
	field_0x1ee4 = NULL;
	field_0x1ee0 = NULL;
	field_0x1ee8 = NULL;
	field_0x1eec.mInit();
}

// FUNCTION: STARFLEETOP 0x006a95f0
unsigned char tView3DExt::mDone()
{
	if ( mVtxCache )
	{
		delete [] mVtxCache;
		mVtxCache = NULL;
		mVtxCacheSize = 0;
	}
	return true;
}

// HYPOTHESIS: the two light types with a range share an inlined test of the box around the light
// (the range is copied for each test and read again after it); its original name is not known.
static inline bool fn_006a9790_InRange( const tPoint3 &point, const tPoint3 &pos, float range )
{
	return range != 0.0f && fabs( point.x - pos.x ) <= range && fabs( point.y - pos.y ) <= range
		&& fabs( point.z - pos.z ) <= range;
}

// The sum of the enabled lights' colours at a point with the given normal, each part at most 1.
// HYPOTHESIS: a light record holds its type first, its colour at +0x1c and its range at +0x28 (for
// a directional light, type 0, a factor); type 5 lights by the height of the normal alone.
// FUNCTION: STARFLEETOP 0x006a9790
tPoint3 tView3DExt::mCalcLightColor( const tPoint3 &point, const tPoint3 &normal ) const
{
	tPoint3 color( 0.0f, 0.0f, 0.0f );
	for ( unsigned int i = 0; i < 0x40; i++ )
	{
		if ( !field_0x1778[i] )
			break;

		const char *light = field_0x778[i];
		float level;
		switch ( *(const int *)light )
		{
		case 0:
			level = -( ( (const tPoint3 *)field_0x1ab8 )[i] * normal * *(const float *)( light + 0x28 ) );
			if ( level < 0.0f )
				level = 0.0f;
			break;
		case 1:
			if ( fn_006a9790_InRange( point, ( (const tPoint3 *)field_0x17b8 )[i], *(const float *)( light + 0x28 ) )
				&& *(const float *)( light + 0x28 ) != 0.0f )
			{
				tPoint3 dir = ( (const tPoint3 *)field_0x17b8 )[i] - point;
				float length = dir.mLength();
				dir /= length;
				float fade = 1.0f - length * field_0x1db8[i];
				level = dir * normal * fade;
				if ( level < 0.0f )
					level = 0.0f;
			}
			else
				level = 0.0f;
			break;
		case 2:
		case 3:
		case 4:
			level = 0.0f;
			break;
		case 5:
			if ( fn_006a9790_InRange( point, ( (const tPoint3 *)field_0x17b8 )[i], *(const float *)( light + 0x28 ) )
				&& *(const float *)( light + 0x28 ) != 0.0f )
			{
				tPoint3 dir = ( (const tPoint3 *)field_0x17b8 )[i] - point;
				tPoint3 up( 0.0f, 1.0f, 0.0f );
				float fade = 1.0f - dir * dir * field_0x1db8[i] * field_0x1db8[i];
				level = (float)fabs( up * normal ) * fade;
				if ( level < 0.0f )
					level = 0.0f;
			}
			else
				level = 0.0f;
			break;
		case 6:
			level = 0.0f;
			break;
		default:
			level = 0.0f;
			break;
		}
		tPoint3 part = *(const tPoint3 *)( light + 0x1c ) * level;
		color += part;
	}

	if ( color.x > 1.0f )
		color.x = 1.0f;
	if ( color.y > 1.0f )
		color.y = 1.0f;
	if ( color.z > 1.0f )
		color.z = 1.0f;
	return color;
}

// FUNCTION: STARFLEETOP 0x006a9c60
tView3DExt::tView3DExt()
	: field_0x55c( tMatrix::kIdentity4x4 ),
	  field_0x5a0( tMatrix::kIdentity4x4 ),
	  field_0x5e4( tMatrix::kIdentity4x4 ),
	  field_0x628( tMatrix::kIdentity4x4 ),
	  field_0x66c( tMatrix::kIdentity4x4 ),
	  field_0x6b0( tMatrix::kIdentity4x4 ),
	  field_0x738( 1.0f, 0.0f, 0.0f ),
	  field_0x744( 0.0f, 0.0f, 0.0f ),
	  field_0x750( 0.0f, 0.0f, 0.0f )
{
	mVtxCache = NULL;
	mVtxCacheSize = 0;
	mVtxCacheEnd = NULL;
	field_0x10 = 0;
	field_0x554 = NULL;
	field_0x558 = NULL;
	field_0x75c = 0.0f;
	field_0x760 = 0.0f;
	field_0x764 = 0.0f;
	field_0x768 = 0.0f;
	field_0x76c = 0.0f;
	field_0x770 = 0.0f;
	fClipMin.x = 0.0f;
	fClipMin.y = 0.0f;
	fClipMax.x = 0.0f;
	fClipMax.y = 0.0f;
	field_0x1ebc = 7;
	field_0x1ec0 = 0;
	field_0x1ec4 = 1;
	field_0x1ec8 = 1;
	field_0x1ecc = 5;
	field_0x1ed0 = 1;
	mSetGlobalBlend( 1.0f );
	field_0x1ed8 = false;
	field_0x1edc = NULL;
	field_0x1ee4 = NULL;
	field_0x1ee0 = NULL;
	field_0x1ee8 = NULL;
	field_0x774 = -1;
	field_0x1eec.mInit();
	for ( int i = 0; i < 0x40; i++ )
		field_0x1778[i] = false;
}
