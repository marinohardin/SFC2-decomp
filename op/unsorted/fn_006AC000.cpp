// Unit:      unsorted/fn_006AC000.cpp
// Functions: 0x006ac5a0 to 0x006ac900, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define tView3DExt_vertex_unions   // MATCH-ONLY: the whole vertex record (tView3DExt.h)

#include "unsorted/tView3DExt.h"

// FUNCTION: STARFLEETOP 0x006ac5a0
unsigned char tView3DExt::vfunction81(int count, void **faces, bool param_3)
{
	int modes = vfunction96();
	unsigned char alphaTest = mAlphaTestEnable( 0 );
	mAlphaTestEnable( alphaTest );
	if ( !( mGetCaps() & 0x20 ) )
	{
		mSetupTexture( (eMultipassTextures)0 );
		return mDrawPolygonListSelectTexture( (eTextureSelect)1, count, (tPolyFaceEx**)faces, param_3 );
	}
	if ( vfunction53() )
		return mDrawPolygonListSelectTexture( (eTextureSelect)0, count, (tPolyFaceEx**)faces, param_3 );
	if ( !alphaTest )
	{
		if ( !( modes & 1 ) )
		{
			mSetupTexture( (eMultipassTextures)0 );
			return mDrawPolygonListSelectTexture( (eTextureSelect)1, count, (tPolyFaceEx**)faces, param_3 );
		}
	}
	else if ( !( modes & 2 ) )
	{
		mSetupTexture( (eMultipassTextures)0 );
		return mDrawPolygonListSelectTexture( (eTextureSelect)1, count, (tPolyFaceEx**)faces, param_3 );
	}
	mSetupTexture( (eMultipassTextures)2 );
	mDrawPolygonListSelectTexture( (eTextureSelect)2, count, (tPolyFaceEx**)faces, param_3 );
	unsigned char lighting = mEnableLighting( 0 );
	unsigned char blend = mBlendEnable( 1 );
	vfunction42( 1, 4 );
	mSetupTexture( (eMultipassTextures)1 );
	unsigned char result = mDrawPolygonListSelectTexture( (eTextureSelect)1, count, (tPolyFaceEx**)faces, param_3 );
	mBlendEnable( blend );
	mEnableLighting( lighting );
	mSetupTexture( (eMultipassTextures)0 );
	return result;
}

// HYPOTHESIS: a global tMatrix at 0x00c7c380, from the call to mIdentity and the flag stored at
// +0x41; its name is not known.
// FUNCTION: STARFLEETOP 0x006ac760
tMatrix g_00c7c380;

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
				mDrawPolygon( count, 0, param_2, field_0x1ec0 ^ back );
			}
		}
	}
}

// Draws the cached vertices by primitive type. When the primitive goes on (`last` is 0), the
// vertices the next part shares with this one move to the front of the cache.
// FUNCTION: STARFLEETOP 0x006ac900
unsigned char tView3DExt::mFlushPrimitiveVtxs( unsigned char last )
{
	int texture = field_0x1eec.field_0x38;
	unsigned int flags = ( field_0x1ecc == 4 ? 4 : 0 ) | ( field_0x1ecc == 5 ? 2 : 0 ) | ( texture != 0 ? 1 : 0 );
	int i;

	switch ( field_0x1eec.field_0x00 )
	{
		case 0:
			field_0x1f2c[0] += field_0x1eec.field_0x04;
			mDrawPoints( texture, field_0x1eec.field_0x04 );
			field_0x1eec.field_0x04 = 0;
			break;
		case 1:
		{
			int count = field_0x1eec.field_0x04;
			for ( i = 1; i < count; i += 2 )
			{
				field_0x14[0] = i - 1;
				field_0x14[1] = i;
				field_0x1f2c[1]++;
				if ( mClipLine( flags ) )
				{
					field_0x1f2c[6]++;
					mDrawLine( texture );
				}
			}
			if ( !last )
				field_0x1eec.field_0x04 = 0;
			break;
		}
		case 2:
		{
			int count = field_0x1eec.field_0x04;
			for ( i = 1; i < count; i++ )
			{
				field_0x14[0] = i - 1;
				field_0x14[1] = i;
				field_0x1f2c[1]++;
				if ( mClipLine( flags ) )
				{
					field_0x1f2c[6]++;
					mDrawLine( texture );
				}
			}
			if ( !last )
			{
				mVtxCache[0] = mVtxCache[count - 1];
				field_0x1eec.field_0x04 = 1;
			}
			break;
		}
		case 3:
		{
			int count = field_0x1eec.field_0x04;
			for ( i = field_0x1eec.field_0x3c + 1; i < count; i++ )
			{
				field_0x14[0] = i - 1;
				field_0x14[1] = i;
				field_0x1f2c[1]++;
				if ( mClipLine( flags ) )
				{
					field_0x1f2c[6]++;
					mDrawLine( texture );
				}
			}
			if ( last )
			{
				field_0x14[0] = count - 1;
				field_0x14[1] = 0;
				field_0x1f2c[1]++;
				if ( mClipLine( flags ) )
				{
					field_0x1f2c[6]++;
					mDrawLine( texture );
				}
			}
			else
			{
				mVtxCache[1] = mVtxCache[0x14f];
				field_0x1eec.field_0x04 = 2;
			}
			break;
		}
		case 4:
		{
			int count = field_0x1eec.field_0x04;
			for ( i = 2; i < count; i += 3 )
			{
				field_0x14[0] = i - 2;
				field_0x14[1] = i - 1;
				field_0x14[2] = i;
				mFlushPolygon( flags, texture, 3 );
			}
			field_0x1eec.field_0x04 = 0;
			break;
		}
		case 5:
		{
			int count = field_0x1eec.field_0x04;
			for ( i = 2; i < count; i++ )
			{
				field_0x14[0] = i - 2;
				field_0x14[1] = i - 1;
				field_0x14[2] = i;
				mFlushPolygon( flags, texture, 3 );
			}
			if ( !last )
			{
				mVtxCache[0] = mVtxCache[0x14e];
				mVtxCache[1] = mVtxCache[0x14f];
				field_0x1eec.field_0x04 = 2;
			}
			break;
		}
		case 6:
		{
			int count = field_0x1eec.field_0x04;
			for ( i = 2; i < count; i++ )
			{
				field_0x14[0] = 0;
				field_0x14[1] = i - 1;
				field_0x14[2] = i;
				mFlushPolygon( flags, texture, 3 );
			}
			if ( !last )
			{
				mVtxCache[1] = mVtxCache[0x14f];
				field_0x1eec.field_0x04 = 2;
			}
			break;
		}
		case 7:
		{
			int count = field_0x1eec.field_0x04;
			for ( i = 3; i < count; i += 4 )
			{
				field_0x14[0] = i - 3;
				field_0x14[1] = i - 2;
				field_0x14[2] = i - 1;
				field_0x14[3] = i;
				mFlushPolygon( flags, texture, 4 );
			}
			field_0x1eec.field_0x04 = 0;
			break;
		}
		case 8:
		{
			int count = field_0x1eec.field_0x04;
			for ( i = 3; i < count; i += 2 )
			{
				field_0x14[0] = i - 2;
				field_0x14[1] = i - 3;
				field_0x14[2] = i - 1;
				field_0x14[3] = i;
				mFlushPolygon( flags, texture, 4 );
			}
			if ( !last )
			{
				mVtxCache[0] = mVtxCache[0x14e];
				mVtxCache[1] = mVtxCache[0x14f];
				field_0x1eec.field_0x04 = 2;
			}
			break;
		}
		case 9:
			for ( i = 0; i < field_0x1eec.field_0x04; i++ )
				field_0x14[i] = i;
			mFlushPolygon( flags, texture, field_0x1eec.field_0x04 );
			if ( !last )
			{
				mVtxCache[1] = mVtxCache[0x14f];
				field_0x1eec.field_0x04 = 2;
			}
			break;
		default:
			return false;
	}
	field_0x1eec.field_0x3c = 1;
	return true;
}
