// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define tD3DViewMgr_draw_slots    // MATCH-ONLY: mDrawPolygon, mDrawLine, mDrawPoints (tD3DViewMgr.h)
#include "dmp3d/dx6/d3denum.h"
#include <d3dtypes.h>
#include "dmp3d/d3d/tD3DViewMgr.h"
#include "unsorted/tParams.h"

// The device and mode records have no name in the evidence: the offsets are d3denum.h's. A mode's
// +0x08 and +0x0c are its height and width.

// FUNCTION: STARFLEETOP 0x006ab280
unsigned char CanRenderAtModeHW( D3DEnum_DriverInfo *driver, tParams &params )
{
	for ( char *device = driver->field_0x364; device; device = *(char **)( device + 0x14c ) )
	{
		if ( *(int *)( device + 0x138 ) )
		{
			for ( char *mode = *(char **)( device + 0x148 ); mode; mode = *(char **)( mode + 0xa4 ) )
			{
				if ( *(unsigned long *)( mode + 0x54 ) == params.field_14
					&& *(unsigned long *)( mode + 0x0c ) == params.field_0c
					&& *(unsigned long *)( mode + 0x08 ) == params.field_10 )
				{
					params.field_00 = driver;
					params.field_08 = mode;
					params.field_04 = device;
					return 1;
				}
			}
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x006ab2f0
unsigned char CanRenderAtMode( D3DEnum_DriverInfo *driver, tParams &params )
{
	for ( char *device = driver->field_0x364; device; device = *(char **)( device + 0x14c ) )
	{
		for ( char *mode = *(char **)( device + 0x148 ); mode; mode = *(char **)( mode + 0xa4 ) )
		{
			if ( *(unsigned long *)( mode + 0x54 ) == params.field_14
				&& *(unsigned long *)( mode + 0x0c ) == params.field_0c
				&& *(unsigned long *)( mode + 0x08 ) == params.field_10 )
			{
				params.field_00 = driver;
				params.field_08 = mode;
				params.field_04 = device;
				return 1;
			}
		}
	}
	return 0;
}

#include "Tiger/tvectormath.h"

// HYPOTHESIS: a global tMatrix at 0x00c7c2a8, from the call to mIdentity and the flag stored at
// +0x41; its name is not known.
// FUNCTION: STARFLEETOP 0x006ab360
tMatrix g_00c7c2a8;

// FUNCTION: STARFLEETOP 0x006ab380
void tD3DViewMgr::tD3DBatch::mRealFlush()
{
	if ( field_1cc0 )
	{
		switch ( field_1cbc )
		{
		case 4:
			field_1cc0->vtbl->DrawIndexedPrimitive( field_1cc0, 4, 0x1c4, field_0000, field_1cb0, field_1b00, field_1cb4 * 3, 0x1c );
			break;
		case 1:
			field_1cc0->vtbl->DrawPrimitive( field_1cc0, 1, 0x1c4, field_0000, field_1cb0, 0x1c );
			break;
		}
	}
	field_1cb0 = 0;
	field_1cb4 = 0;
	field_1cb8 = field_0000;
	field_1cbc = -1;
}

// 1.5 * 2^23: adding it rounds a float and leaves the integer in the low mantissa bits.
static const float kFloatToInt = 12582912.0f;    // 0x007b96b8

// MATCH-ONLY: this helper and the next have no address of their own; mDrawPolygon expands both
// three times, mDrawLine once. The union, not a cast, gives the original's stack slots.
// Packs the vertex's colour with the view's alpha.
static inline unsigned long fn_006ab410_Color( const tView3DExt::tPolyVtx &v, unsigned long alpha )
{
	union { float f; short s; } r, g, b;
	r.f = v.field_0x34 * 255.0f + kFloatToInt;
	g.f = v.field_0x38 * 255.0f + kFloatToInt;
	b.f = v.field_0x3c * 255.0f + kFloatToInt;
	return ( ( ( ( ( alpha << 8 ) | r.s ) << 8 ) | g.s ) << 8 ) | b.s;
}

// Projects the vertex unless that is done (flag 0x02) and returns the part Direct3D reads: the
// record from +0x14 on is a D3DTLVERTEX.
static inline const D3DTLVERTEX &fn_006ab410_Project( tView3DExt::tPolyVtx &v )
{
	if ( !( v.field_0x00 & 2 ) )
	{
		v.field_0x00 |= 2;
		float reciprocal;
		if ( v.field_0x00 & 0x10 )
			reciprocal = v.field_0x20;
		else
		{
			v.field_0x00 |= 0x10;
			v.field_0x20 = reciprocal = 1.0f / v.field_0x10;
		}
		( (float *)v.field_0x14 )[0] = v.field_0x04 * reciprocal;
		( (float *)v.field_0x14 )[1] = v.field_0x08 * reciprocal;
		( (float *)v.field_0x14 )[2] = v.field_0x0c * reciprocal;
		v.field_0x20 = reciprocal;
	}
	return *(const D3DTLVERTEX *)v.field_0x14;
}

// FUNCTION: STARFLEETOP 0x006ab410
unsigned char tD3DViewMgr::mDrawPolygon( int count, int texture, int texture2, unsigned char reversed )
{
	if ( !field_3c28 )
		return 0;
	if ( field_3c2c )
		return 0;
	if ( field_3c30 <= 0 )
		return 0;

	if ( field_3f58 != texture && field_8009 )
	{
		field_3f58 = texture;
		mSetCurrentTexture( texture, 1 );
	}
	if ( field_3f5c != texture2 )
	{
		field_3f5c = texture2;
		mSetCurrentTexture( texture2, 0 );
	}

	// The batch has indices for 0x48 triangles.
	tD3DBatch *batch = &field_1f4c;
	if ( batch->field_1cbc != 4 || batch->field_1cb4 + count - 2 >= sizeof( batch->field_1b00 ) / ( 3 * sizeof( batch->field_1b00[0] ) ) )
	{
		if ( batch->field_1cb0 )
			batch->mRealFlush();
		batch->field_1cbc = 4;
	}

	unsigned long alpha = field_0x1ed9;
	int step = reversed ? -1 : 1;
	int corner = reversed ? count - 1 : 0;
	int first = field_1f4c.field_1cb0++;
	D3DTLVERTEX *out = (D3DTLVERTEX *)field_1f4c.field_1cb8;

	tPolyVtx *vtx = &mVtxCache[field_0x14[corner]];
	corner += step;
	*(unsigned long *)vtx->field_0x24 = fn_006ab410_Color( *vtx, alpha );
	*out++ = fn_006ab410_Project( *vtx );
	vtx = &mVtxCache[field_0x14[corner]];
	corner += step;
	*(unsigned long *)vtx->field_0x24 = fn_006ab410_Color( *vtx, alpha );
	*out++ = fn_006ab410_Project( *vtx );

	unsigned short *index = &field_1f4c.field_1b00[field_1f4c.field_1cb4 * 3];
	for ( int i = 2; i < count; i++ )
	{
		vtx = &mVtxCache[field_0x14[corner]];
		corner += step;
		*(unsigned long *)vtx->field_0x24 = fn_006ab410_Color( *vtx, alpha );
		*out++ = fn_006ab410_Project( *vtx );
		index[0] = first;
		index[1] = field_1f4c.field_1cb0;
		index[2] = ++field_1f4c.field_1cb0;
		index += 3;
		field_1f4c.field_1cb4++;
	}
	field_1f4c.field_1cb0++;
	field_1f4c.field_1cb8 = out;
	return 1;
}

// FUNCTION: STARFLEETOP 0x006ab830
unsigned char tD3DViewMgr::mDrawLine( int texture )
{
	if ( !field_3c28 )
		return 0;
	if ( field_3c2c )
		return 0;
	if ( field_3c30 <= 0 )
		return 0;

	tD3DBatch *batch = &field_1f4c;
	if ( batch->field_1cb0 )
	{
		// MATCH-ONLY: mRealFlush written out, as the original expands it here (mDrawPolygon calls it).
		if ( batch->field_1cc0 )
		{
			switch ( batch->field_1cbc )
			{
			case 4:
				batch->field_1cc0->vtbl->DrawIndexedPrimitive( batch->field_1cc0, 4, 0x1c4, batch->field_0000, batch->field_1cb0, batch->field_1b00, batch->field_1cb4 * 3, 0x1c );
				break;
			case 1:
				batch->field_1cc0->vtbl->DrawPrimitive( batch->field_1cc0, 1, 0x1c4, batch->field_0000, batch->field_1cb0, 0x1c );
				break;
			}
		}
		batch->field_1cb0 = 0;
		batch->field_1cb4 = 0;
		batch->field_1cb8 = batch->field_0000;
		batch->field_1cbc = -1;
	}

	D3DTLVERTEX line[2];
	unsigned long alpha = field_0x1ed9;
	for ( int i = 0; i < 2; i++ )
	{
		tPolyVtx &vtx = mVtxCache[field_0x14[i]];
		const D3DTLVERTEX &projected = fn_006ab410_Project( vtx );
		if ( !( vtx.field_0x00 & 8 ) )
		{
			vtx.field_0x00 |= 8;
			*(unsigned long *)vtx.field_0x24 = fn_006ab410_Color( vtx, alpha );
		}
		D3DTLVERTEX &out = line[i];
		out.sx = projected.sx;
		out.sy = projected.sy;
		out.sz = projected.sz;
		out.rhw = projected.rhw;
		out.color = projected.color;
		out.tu = projected.tu;
		out.tv = projected.tv;
		out.specular = 0xffffffff;
	}

	if ( field_3f58 != 0 && field_8009 )
	{
		field_3f58 = 0;
		mSetCurrentTexture( 0, 1 );
	}
	if ( field_3f5c != texture )
	{
		field_3f5c = texture;
		mSetCurrentTexture( texture, 0 );
	}

	// Type 2 is a list of lines.
	bool drawn = field_7f64->vtbl->DrawPrimitive( field_7f64, 2, 0x1c4, line, 2, 0xc ) == 0;
	return drawn;
}

// MATCH-ONLY: mRealFlush (0x006ab380) written out for mDrawPoints, where the original expands it
// twice; a call to the member itself stays a call.
static __forceinline void fn_006aba70_Flush( tD3DViewMgr::tD3DBatch *batch )
{
	if ( batch->field_1cc0 )
	{
		switch ( batch->field_1cbc )
		{
		case 4:
			batch->field_1cc0->vtbl->DrawIndexedPrimitive( batch->field_1cc0, 4, 0x1c4, batch->field_0000, batch->field_1cb0, batch->field_1b00, batch->field_1cb4 * 3, 0x1c );
			break;
		case 1:
			batch->field_1cc0->vtbl->DrawPrimitive( batch->field_1cc0, 1, 0x1c4, batch->field_0000, batch->field_1cb0, 0x1c );
			break;
		}
	}
	batch->field_1cb0 = 0;
	batch->field_1cb4 = 0;
	batch->field_1cb8 = batch->field_0000;
	batch->field_1cbc = -1;
}

// FUNCTION: STARFLEETOP 0x006aba70
unsigned char tD3DViewMgr::mDrawPoints( int texture, int count )
{
	if ( !field_3c28 )
		return 0;
	if ( field_3c2c )
		return 0;
	if ( field_3c30 <= 0 )
		return 0;

	// The original compares stage 1's texture with this one, then empties the stage; kept.
	if ( field_3f58 != texture && field_8009 )
	{
		field_3f58 = 0;
		mSetCurrentTexture( 0, 1 );
	}
	if ( field_3f5c != texture )
	{
		field_3f5c = texture;
		mSetCurrentTexture( texture, 0 );
	}

	tD3DBatch *batch = &field_1f4c;
	if ( batch->field_1cbc != 1 )
	{
		if ( batch->field_1cb0 )
			fn_006aba70_Flush( batch );
		batch->field_1cbc = 1;
	}

	unsigned long alpha = field_0x1ed9;
	const float minX = fClipMin.x;
	const float minY = fClipMin.y;
	const float maxX = fClipMax.x;
	const float maxY = fClipMax.y;
	for ( int i = 0; i < count; i++ )
	{
		tPolyVtx &vtx = mVtxCache[i];
		float w = vtx.field_0x10;
		if ( -w > vtx.field_0x0c || vtx.field_0x0c > w
			|| w * minX > vtx.field_0x04 || w * maxX < vtx.field_0x04
			|| w * minY > vtx.field_0x08 || w * maxY < vtx.field_0x08 )
			continue;

		fn_006ab410_Project( vtx );
		if ( !( vtx.field_0x00 & 8 ) )
		{
			vtx.field_0x00 |= 8;
			*(unsigned long *)vtx.field_0x24 = fn_006ab410_Color( vtx, alpha );
		}
		*(D3DTLVERTEX *)batch->field_1cb8 = *(const D3DTLVERTEX *)vtx.field_0x14;
		batch->field_1cb8 = (D3DTLVERTEX *)batch->field_1cb8 + 1;
		if ( ++batch->field_1cb0 >= sizeof( batch->field_0000 ) / sizeof( D3DTLVERTEX ) )
		{
			fn_006aba70_Flush( batch );
			batch->field_1cbc = 1;
		}
	}
	return 1;
}

// HYPOTHESIS: a global tMatrix at 0x00c7c2f0, from the call to mIdentity and the flag stored at
// +0x41; its name is not known.
// FUNCTION: STARFLEETOP 0x006abdc0
tMatrix g_00c7c2f0;

// HYPOTHESIS: a global tMatrix at 0x00c7c338, from the call to mIdentity and the flag stored at
// +0x41; its name is not known.
// FUNCTION: STARFLEETOP 0x006abde0
tMatrix g_00c7c338;
