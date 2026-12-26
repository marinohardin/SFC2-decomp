// Unit:      unsorted/fn_006AC000.cpp
// Functions: 0x006ac5a0 to 0x006ac900, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tView3DExt.h"

// FUNCTION: STARFLEETOP 0x006ac5a0
unsigned char tView3DExt::vfunction81(int count, void **faces, bool param_3)
{
	int modes = vfunction96();
	unsigned char alphaTest = mAlphaTestEnable( 0 );
	mAlphaTestEnable( alphaTest );
	if ( !( mGetCaps() & 0x20 ) )
	{
		vfunction54( 0 );
		return vfunction97( 1, count, faces, param_3 );
	}
	if ( vfunction53() )
		return vfunction97( 0, count, faces, param_3 );
	if ( !alphaTest )
	{
		if ( !( modes & 1 ) )
		{
			vfunction54( 0 );
			return vfunction97( 1, count, faces, param_3 );
		}
	}
	else if ( !( modes & 2 ) )
	{
		vfunction54( 0 );
		return vfunction97( 1, count, faces, param_3 );
	}
	vfunction54( 2 );
	vfunction97( 2, count, faces, param_3 );
	unsigned char lighting = mEnableLighting( 0 );
	unsigned char blend = mBlendEnable( 1 );
	vfunction42( 1, 4 );
	vfunction54( 1 );
	unsigned char result = vfunction97( 1, count, faces, param_3 );
	mBlendEnable( blend );
	mEnableLighting( lighting );
	vfunction54( 0 );
	return result;
}

// FUNCTION: STARFLEETOP 0x006ac780
void tView3DExt::tPrimitive::mInit()
{
	field_0x00 = -1;
	field_0x04 = 0;
	field_0x08 = 0.0f;
	field_0x0c = 0.0f;
	field_0x10.x = 1.0f;
	field_0x10.y = 1.0f;
	field_0x10.z = 1.0f;
	field_0x1c.x = 1.0f;
	field_0x1c.y = 1.0f;
	field_0x1c.z = 1.0f;
	field_0x28 = 1.0f;
	field_0x2c = 1.0f;
	field_0x30 = 1.0f;
	field_0x34 = 0;
	field_0x38 = 0;
	field_0x3c = 0;
}

// FUNCTION: STARFLEETOP 0x006ac7c0
unsigned char tView3DExt::mBeginPrimitive( ePrimitiveType param_1 )
{
	if ( param_1 >= 0 && param_1 <= 9 )
	{
		field_0x1eec.field_0x00 = param_1;
		field_0x1eec.field_0x04 = 0;
		field_0x1eec.field_0x10.mSet( 1.0f, 1.0f, 1.0f );
		field_0x1eec.field_0x3c = 0;
		return true;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x006ac810
unsigned char tView3DExt::mEndPrimitive()
{
	unsigned char result = mFlushPrimitiveVtxs( 1 );
	field_0x1eec.field_0x00 = -1;
	field_0x1eec.field_0x04 = 0;
	return result;
}

// FUNCTION: STARFLEETOP 0x006ac830
void tView3DExt::mFlushPolygon( unsigned long param_1, int param_2, int param_3 )
{
	if ( param_3 == 3 )
		field_0x1f2c[2]++;
	else if ( param_3 == 4 )
		field_0x1f2c[3]++;
	else if ( param_3 > 4 )
		field_0x1f2c[4]++;
	int count = mClip( param_3, param_1 );
	if ( count >= 3 )
	{
		float area = mGetPolyNormalZ();
		if ( area != 0.0f )
		{
			int back = area > 0.0f ? 0 : 1;
			if ( !field_0x1ec8 || ( ( field_0x1ebc == 7 ) ^ field_0x1ec8 ^ back ) & 1 )
			{
				field_0x1f2c[7] += count - 2;
				vfunction98( count, 0, param_2, field_0x1ec0 ^ back );
			}
		}
	}
}
