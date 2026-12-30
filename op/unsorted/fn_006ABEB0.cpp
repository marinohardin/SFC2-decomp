#define tView3DExt_draw_list   // MATCH-ONLY: slot 96 under its own name (tView3DExt.h)
#include "unsorted/tView3DExt.h"

// A material (name from the SDK's symbol of mSubmitMaterials), 0x24 bytes.
// HYPOTHESIS: the members, from their uses in 0x006abfc0.
struct tMaterial
{
	unsigned int	field_0x00;    // flags: 1 textured, 2 and 4 the kinds of shading, 0x10 blended, 0x20 has a second texture
	tGLRgbQuad		field_0x04;    // the colour
	float			field_0x08;    // added to each part of the light
	int				field_0x0c[2];
	int				field_0x14;    // the first texture
	int				field_0x18;
	int				field_0x1c;    // the second texture
	int				field_0x20;
};
typedef char tMaterial_size_is_0x24[ sizeof( tMaterial ) == 0x24 ? 1 : -1 ];

// A polygon (name from the SDK's symbol of 0x006abfc0) and its corner, 0x1c bytes.
// HYPOTHESIS: the members, from their uses in 0x006abfc0.
struct tPolyFaceEx
{
	struct fn_006abfc0_Corner
	{
		unsigned short	field_0x00;    // the vertex's index
		char			field_0x02[2];    // written out: tPoint3 has byte alignment
		tPoint3			field_0x04;    // the normal
		float			field_0x10;    // the texture coordinates
		float			field_0x14;
		int				field_0x18;
	};

	int					field_0x00;    // the number of corners
	int					field_0x04;    // the material's index
	tPoint3				field_0x08;    // the normal
	int					field_0x14;
	fn_006abfc0_Corner	*field_0x18;
};
typedef char tPolyFaceEx_corner_size_is_0x1c[ sizeof( tPolyFaceEx::fn_006abfc0_Corner ) == 0x1c ? 1 : -1 ];

// FUNCTION: STARFLEETOP 0x006abeb0
float tView3DExt::mGetPolyNormalZ()
{
	fn_006abe00_Vtx *a = mVtxCache + field_0x14[0];
	fn_006abe00_Vtx *b = mVtxCache + field_0x14[1];
	fn_006abe00_Vtx *c = mVtxCache + field_0x14[2];
	float ia, ib, ic;

	if ( a->field_0x00 & 0x10 )
		ia = a->field_0x20;
	else
	{
		ia = 1.0f / a->field_0x10;
		a->field_0x00 |= 0x10;
		a->field_0x20 = ia;
	}

	if ( b->field_0x00 & 0x10 )
		ib = b->field_0x20;
	else
	{
		ib = 1.0f / b->field_0x10;
		b->field_0x00 |= 0x10;
		b->field_0x20 = ib;
	}

	if ( c->field_0x00 & 0x10 )
		ic = c->field_0x20;
	else
	{
		ic = 1.0f / c->field_0x10;
		c->field_0x00 |= 0x10;
		c->field_0x20 = ic;
	}

	float x0 = a->field_0x04 * ia;
	float y0 = a->field_0x08 * ia;

	return ( c->field_0x04 * ic - x0 ) * ( b->field_0x08 * ib - y0 )
		- ( c->field_0x08 * ic - y0 ) * ( b->field_0x04 * ib - x0 );
}

// FUNCTION: STARFLEETOP 0x006abf80
void tView3DExt::mSubmitVertices( int count, const tPoint3 *param_2 )
{
	mAssertVtxCache( count );
	field_0x554 = param_2;
	fn_006abe00_Vtx *vtx = mVtxCache;
	for ( int i = 0; i < count; i++ )
	{
		vtx->field_0x00 = 0;
		vtx++;
	}
}

// FUNCTION: STARFLEETOP 0x006abfb0
void tView3DExt::vfunction80( void *param_1 )
{
	field_0x558 = param_1;
}

// FUNCTION: STARFLEETOP 0x006abfc0
unsigned char tView3DExt::mDrawPolygonListSelectTexture( eTextureSelect select, int count, tPolyFaceEx **faces, unsigned char useFaceNormals )
{
	bool blend = field_0x1ed8 ? true : false;
	const tPoint3 *points = field_0x554;
	if ( !points || !field_0x558 )
		return false;

	tPolyVtx *cache = mVtxCache;
	for ( int i = 0; i < count; i++ )
	{
		const tPolyFaceEx *face = faces[i];
		int corners = face->field_0x00;
		const tMaterial *material = &( (const tMaterial *)field_0x558 )[face->field_0x04];
		const tPolyFaceEx::fn_006abfc0_Corner *corner = face->field_0x18;
		int back;

		if ( corners == 3 )
			field_0x1f2c[2]++;
		else if ( corners == 4 )
			field_0x1f2c[3]++;
		else if ( corners > 4 )
			field_0x1f2c[4]++;

		if ( useFaceNormals )
		{
			tPoint3 toPoint = points[corner->field_0x00] - *(const tPoint3 *)field_0x744;
			float side = toPoint * face->field_0x08;
			if ( side == 0.0f )
				continue;
			back = side > 0.0f ? 1 : 0;
			if ( field_0x1ec8 && !( ( field_0x1ec8 ^ back ) & 1 ) )
				continue;
		}

		unsigned int flags = material->field_0x00;
		int texture = material->field_0x14;
		int texture2 = ( flags & 0x20 ) ? material->field_0x1c : 0;
		tPoint3 color( material->field_0x04.field_0x02 * ( 1.0f / 255.0f ), material->field_0x04.field_0x01 * ( 1.0f / 255.0f ), material->field_0x04.field_0x00 * ( 1.0f / 255.0f ) );

		if ( !field_0x1ed0 || !( flags & 1 ) || !texture )
		{
			flags &= ~0x21;
			texture = 0;
			texture2 = 0;
		}
		if ( field_0x1ecc == 3 )
			flags &= ~6;
		else if ( field_0x1ecc == 4 && ( flags & 2 ) )
			flags |= 4;

		if ( flags & 4 )
		{
			flags &= ~2;
			tPoint3 light;
			if ( mLightingEnabled() )
			{
				light = mCalcLightColor( points[corner->field_0x00], face->field_0x08 );
				light.x += material->field_0x08;
				light.y += material->field_0x08;
				light.z += material->field_0x08;
				if ( light.x > 1.0f )
					light.x = 1.0f;
				if ( light.y > 1.0f )
					light.y = 1.0f;
				if ( light.z > 1.0f )
					light.z = 1.0f;
			}
			else
				light.mSet( 1.0f, 1.0f, 1.0f );
			color.x *= light.x;
			color.y *= light.y;
			color.z *= light.z;
		}

		for ( int j = 0; j < corners; j++, corner++ )
		{
			int index = corner->field_0x00;
			field_0x14[j] = index;
			tPolyVtx *vtx = &cache[index];
			if ( !( vtx->field_0x00 & 1 ) )
			{
				field_0x6b0.mTransform( *(tPoint4 *)&vtx->field_0x04, points[index] );
				vtx->field_0x00 = ( vtx->field_0x00 & ~2 ) | 1;
			}
			vtx->field_0x2c = corner->field_0x10;
			vtx->field_0x30 = corner->field_0x14;
			if ( flags & 2 )
			{
				tPoint3 light;
				if ( mLightingEnabled() )
				{
					light = mCalcLightColor( points[index], corner->field_0x04 );
					light.x += material->field_0x08;
					light.y += material->field_0x08;
					light.z += material->field_0x08;
					if ( light.x > 1.0f )
						light.x = 1.0f;
					if ( light.y > 1.0f )
						light.y = 1.0f;
					if ( light.z > 1.0f )
						light.z = 1.0f;
				}
				else
					light.mSet( 1.0f, 1.0f, 1.0f );
				vtx->field_0x34 = light.x * color.x;
				vtx->field_0x38 = light.y * color.y;
				vtx->field_0x3c = light.z * color.z;
			}
			else
			{
				vtx->field_0x34 = color.x;
				vtx->field_0x38 = color.y;
				vtx->field_0x3c = color.z;
			}
		}

		int clipped = mClip( corners, flags );
		if ( clipped < 3 )
			continue;

		if ( !useFaceNormals )
		{
			float area = mGetPolyNormalZ();
			if ( area == 0.0f )
				continue;
			back = area > 0.0f ? 0 : 1;
			if ( field_0x1ec8 && !( ( ( field_0x1ebc == 7 ) ^ field_0x1ec8 ^ back ) & 1 ) )
				continue;
		}

		bool faceBlend = ( flags & 0x10 ) != 0;
		if ( !blend && ( faceBlend ^ field_0x1ed8 ) )
			mEnableGlobalBlend( faceBlend );

		field_0x1f2c[7] += clipped - 2;
		switch ( select )
		{
		case 0:
			vfunction98( clipped, texture, texture2, field_0x1ec0 ^ back );
			break;
		case 1:
			vfunction98( clipped, 0, texture, field_0x1ec0 ^ back );
			break;
		case 2:
			vfunction98( clipped, 0, texture2, field_0x1ec0 ^ back );
			break;
		}
	}

	if ( blend != field_0x1ed8 )
		mEnableGlobalBlend( blend );
	return true;
}
