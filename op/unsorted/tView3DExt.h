//	tView3DExt.h: tView3DExt, the extended view (name from RTTI).
// Evidence:  class (original file unknown)

#ifndef tView3DExt_h
#define tView3DExt_h 1

#include <stddef.h>

#include "Tiger/tvectormath.h"
#include "unsorted/tApp3dBase.h"
#if defined( tView3DExt_typed_members )
#include "unsorted/tGLLightDesc.h"
#endif

class tGLSurface;
struct tPolyFaceEx;
typedef void (*fn_006a9f20_Callback)(tGLSurface *, void *);    // the begin and end callbacks (SDK signature)
// HYPOTHESIS: derived from tView3D (both carry the vtable slots the units call). Its size is
// 0x1f4c: tSWView3D and tD3DViewMgr (allocated as 0x8010 bytes) both start their own members
// there, and no method of this class touches a byte beyond it. No member is named in the exe,
// so the fields carry their offsets, and their types are what the uses prove.
//
// The constructor (0x006a9c60) inlines tView3D's, which stores only its vtable pointer, then
// constructs the members from +0x55c up to +0x1778 before it stores this class's vtable
// pointer, as VC6 does for a class's own members. tView3D is 4 bytes (its vtable pointer).
//
// The vtable is 0x007b9388. Slots 0..85 override tView3D's (tApp3dBase.h declares them);
// slots 86 and up are new here. Slots 85 and 95 hold a shared "return 0" function
// (0x0069f470) and are left undeclared; slots 97 and up are not evidenced.
class tView3DExt : public tView3D {
public:
	// The 64-byte vertex record of the cache (class name from the SDK's symbol of
	// mClipLineToPlane, 0x006b88a0; 0x006b8c30 passes it two entries of the cache). The empty
	// constructor is inferred from the null test the exe makes after operator new, which only a
	// vector new with a constructor emits. +0x2c and +0x30 are copied from the view's +0x1ef4
	// and +0x1ef8, +0x34..+0x3c from its colour.
	struct tPolyVtx
	{
		tPolyVtx() {}

		// Flags, cleared per entry (vfunction79). 0x10: field_0x20 holds 1 / field_0x10
		// (0x006abeb0). 0x100: the outcode, 0x7e00, is computed (0x006b8190): 0x200 and 0x400,
		// x below and above the clip rectangle; 0x800 and 0x1000, y; 0x2000, z below -w; 0x4000,
		// z above w.
		unsigned int	field_0x00;
	// MATCH-ONLY: a unit that defines tView3DExt_vertex_unions before its first include sees the
	// record as its assignment shows it (0x006b8c30): the four words at +0x04 are copied as a
	// tPoint4 and again as an array, the four at +0x14 twice, both times as a tPoint4. The
	// other units (fn_006ABEB0.cpp, tView3DExt_006AD130.cpp) still read the same words as plain floats.
	#if defined( tView3DExt_vertex_unions )
		union
		{
			tPoint4		field_0x04;    // x, y, z, w
			float		field_0x04_array[4];
		};
		union
		{
			tPoint4		field_0x14;    // w (+0x20): 1 / w, cached
			tPoint4		field_0x14_point;
		};
		// HYPOTHESIS: two members of four bytes each; nothing shows their types
		float			field_0x24;
		float			field_0x28;
		float			field_0x2c;    // the view's +0x1ef4 (vfunction71)
		float			field_0x30;    // the view's +0x1ef8
		// HYPOTHESIS: a colour point; tPoint3's operator= makes the record's assignment memberwise
		tPoint3			field_0x34;    // colour (vfunction71)
	#else
		float			field_0x04;    // x
		float			field_0x08;    // y
		float			field_0x0c;    // z
		float			field_0x10;    // w
		char			field_0x14[0x0c];
		float			field_0x20;    // 1 / w, cached
		char			field_0x24[0x08];
		float			field_0x2c;    // the view's +0x1ef4 (vfunction71)
		float			field_0x30;    // the view's +0x1ef8
		float			field_0x34;    // colour (vfunction71)
		float			field_0x38;
		float			field_0x3c;
	#endif
	};

	// The 0x40-byte member at the view's +0x1eec (class name from the SDK's symbol of mInit,
	// 0x006ac780, which sets +0x00 to -1, the next three words to 0 and the following eight to
	// 1.0). Fields carry their offsets in this struct; the view's offset is 0x1eec more.
	struct tPrimitive
	{
		void	mInit();

		int					field_0x00;    // -1, or 0..9 (vfunction68)
		int					field_0x04;    // the next cache entry, below 0x150
		float				field_0x08;    // vfunction74
		float				field_0x0c;
		// HYPOTHESIS: a point; vfunction73 takes a tPoint3 * and vfunction68 sets it with tPoint3::mSet
		tPoint3				field_0x10;    // vfunction73
		// HYPOTHESIS: a colour point; vfunction77 sets it with tPoint3::mSet (the store order shows it)
		tPoint3				field_0x1c;    // vfunction77, vfunction76
		float				field_0x28;
		float				field_0x2c;
		float				field_0x30;
		int					field_0x34;
		unsigned int		field_0x38;    // at most 0x1000, vfunction78
		int					field_0x3c;
	};

	// Which of a material's two textures a list is drawn with (name from the SDK's symbol of
	// 0x006abfc0). The enumerators are not known, so none is declared: 0 passes both textures to
	// slot 97, 1 the first and 2 the second.
	enum eTextureSelect
	{
	};

	tView3DExt();    // 0x006a9c60
	virtual ~tView3DExt();    // slot 0, 0x006a9e80 is its deleting destructor

	// Overrides, by tView3D's names (SDK symbols).
	virtual void mSetDriver(int);    // 0x006aa6d0, stores its argument at +0x774
	virtual unsigned char mDone();    // 0x006a95f0, frees the vertex cache
	virtual fn_006a9f20_Callback mSetBeginCallback(fn_006a9f20_Callback, void *);    // 0x006a9f20, returns the old callback
	virtual fn_006a9f20_Callback mGetBeginCallback();    // 0x006a9f40
	virtual fn_006a9f20_Callback mSetEndCallback(fn_006a9f20_Callback, void *);    // 0x006a9f50, likewise
	virtual fn_006a9f20_Callback mGetEndCallback();    // 0x006a9f70
	virtual void mSetViewport(int, int, int, int);    // 0x006aa000
	virtual void mGetViewport(int *, int *, int *, int *);    // 0x006aa080, reads it back
	virtual unsigned int mSetCullMode(unsigned int);    // 0x006a9670, returns the old setting
	virtual unsigned int mGetCullMode();    // 0x006a96d0
	virtual unsigned int mSetShadeMode(unsigned int);    // 0x006a96e0, accepts 3..5
	virtual unsigned int mGetShadeMode();    // 0x006a9700
	virtual unsigned int mSetWinding(unsigned int);    // 0x006a9620, accepts 6 and 7
	virtual unsigned int mGetWinding();    // 0x006a9660
	virtual unsigned long mGetMaxNumLights() const;    // 0x006a9aa0, returns 0x40
	virtual void mSetLightDescription(unsigned long, const tGLLightDesc &);    // 0x006a9ab0, a 0x40-byte light
	virtual void mGetLightDescription(unsigned long, tGLLightDesc &) const;    // 0x006a9ba0
	virtual void mSetLightPosition(const tPoint3 &);    // 0x006a9f80, normalizes into +0x738
	virtual const tPoint3 &mGetLightPosition();    // 0x006a9ff0, the vector at +0x738
	virtual unsigned char mEnableLighting(unsigned char);    // 0x006a9c20, returns the old flag
	virtual unsigned char mLightingEnabled();    // 0x0069f190
	virtual unsigned char mEnableLight(unsigned long, unsigned char);    // 0x006a9c40, false past 0x40
	virtual float mSetGlobalBlend(float);    // 0x006a9710, clamps to 0..1 and keeps a byte copy
	virtual float mGetGlobalBlend();    // 0x006a9780
	virtual unsigned char mEnableGlobalBlend(unsigned char);    // 0x0069fda0, returns the old flag
	virtual void mSetCameraMtx(const tMatrix &);    // 0x006aa4a0
	virtual const tMatrix &mGetCameraMtx();    // 0x006aa4d0
	virtual void mGetCameraPosition(tPoint3 &);    // 0x006aa4e0
	virtual void mSetModelMtx(const tMatrix &);    // 0x006aa550
	virtual tMatrix *vfunction59();    // 0x006aa6c0
	virtual void mSetProjMtx(const tMatrix &);    // 0x006aa3f0
	virtual const tMatrix &mGetProjMtx();    // 0x006aa490
	virtual void mSetPerspective(float, float, float);    // 0x006aa1c0, builds through mCreatePerspective and sets through mSetProjMtx
	virtual void mSetOrtho(float, float, float, float, float, float);    // 0x006aa210
	virtual void mSetOrthoIdentity(float, float);    // 0x006aa270
	virtual void mCreatePerspective(tMatrix &, float, float, float);    // 0x006aa0e0
	virtual void mCreateOrthoIdentity(tMatrix &, float, float);    // 0x006aa390
	virtual void mCreateOrtho(tMatrix &, float, float, float, float, float, float);    // 0x006aa2c0
	virtual unsigned char mBeginPrimitive(ePrimitiveType);    // 0x006ac7c0
	virtual unsigned char mEndPrimitive();    // 0x006ac810
	virtual void mVtxCoord(const tPoint3 &);    // 0x006ad130
	virtual void mVtxCoord(float, float, float);    // 0x006ad230
	virtual void mVtxNormal(const tPoint3 &);    // 0x006ad260
	virtual void mVtxNormal(float, float, float);    // 0x006ad2d0
	virtual void mVtxTexCoord(const tPoint2 &);    // 0x006ad300
	virtual void mVtxTexCoord(float, float);    // 0x006ad320
	virtual void mVtxColor(float, float, float);    // 0x006ad340
	virtual void mVtxColor(tGLRgbQuad);    // 0x006ad370
	virtual void mPrimitiveTexID(int);    // 0x006ad3e0
	virtual void mSubmitVertices(int, const tPoint3 *);    // 0x006abf80
	virtual void vfunction80(void *);    // 0x006abfb0
	virtual unsigned char vfunction81(int, void **, bool);    // 0x006ac5a0

	// New slots.
	virtual void mResetCounts();    // slot 86, 0x006aa6e0 clears the counters
	virtual unsigned long mGetRawCountPoints();    // slot 87..94, 0x006aa720..0x006aa790 return the counters
	virtual unsigned long mGetRawCountLines();
	virtual unsigned long mGetRawCountTris();
	virtual unsigned long mGetRawCountQuads();
	virtual unsigned long mGetRawCountNGons();
	virtual unsigned long mGetTrueCountPoints();
	virtual unsigned long mGetTrueCountLines();
	virtual unsigned long mGetTrueCountTris();
	virtual int vfunction96();    // slot 95, not this class's (0x0069f470)
#if defined( tView3DExt_draw_list )	// MATCH-ONLY: seen by the unit that defines it (unsorted/fn_006ABEB0.cpp); the callers use the placeholder
	// slot 96, 0x006abfc0 (name and signature from the SDK's symbol)
	virtual unsigned char mDrawPolygonListSelectTexture( eTextureSelect select, int count, tPolyFaceEx **faces, unsigned char useFaceNormals );
#else
	virtual bool vfunction97(int, int, void **, bool);    // slot 96, 0x006abfc0 draws a list
#endif
	virtual bool vfunction98(int, int, int, unsigned char) = 0;    // slot 97, pure here (+0x184); both implementations return a bool
#ifdef tView3DExt_primitive_slots	// MATCH-ONLY: seen by the unit that defines it (unsorted/fn_006AC000.cpp)
	// HYPOTHESIS: the return types are tSWView3D's; mFlushPrimitiveVtxs (0x006ac900) ignores them
	virtual bool vfunction99( int ) = 0;    // slot 98 (+0x188), draws the line of the first two indices
	virtual bool vfunction100( int, int ) = 0;    // slot 99 (+0x18c), draws the cached points
#endif
#ifdef TVIEW3DEXT_LUMINANCE	// MATCH-ONLY: seen by the unit that defines it (unsorted/tBltPart.cpp)
	virtual unsigned char mEnableLuminanceTexturing( unsigned char enable );    // HYPOTHESIS: slot not known
#endif

	// The clip rectangle mSetViewport writes (public statics, SDK symbols).
	static tPoint2 fClipMin;
	static tPoint2 fClipMax;

protected:
	void	mAssertVtxCache( int count );
	void	mInitExt();    // 0x006a9540, resets the view's state
	float	mGetPolyNormalZ();    // 0x006abeb0, the screen-space cross product of the first three indexed vertices
	unsigned char	mFlushPrimitiveVtxs( unsigned char );    // 0x006ac900 (mEndPrimitive calls it with 1)
	void	mFlushPolygon( unsigned long, int, int );    // 0x006ac830, counts a primitive by type and draws it through vfunction98
	// The clippers (signatures from the SDK's symbols). `flags`: bit 0 interpolates the texture
	// coordinates, bit 1 the colour. `bit` is the plane's outcode, `axis` the coordinate (0 x,
	// 1 y, 2 z), `plane` its limit as a multiple of w.
	int		mClip( int count, unsigned int flags );    // 0x006b8190, returns the clipped vertex count
	int		mClipToPlane( int count, unsigned int flags, unsigned int bit, unsigned int axis, float plane );    // 0x006b8450
	unsigned char	mClipLineToPlane( tPolyVtx *a, tPolyVtx *b, unsigned int flags, unsigned int bit, unsigned int axis, float plane );    // 0x006b88a0
	unsigned char	mClipLine( unsigned int flags );    // 0x006b8c30
	tPoint3	mCalcLightColor( const tPoint3 &, const tPoint3 & ) const;    // 0x006a9790 (mVtxNormal calls it), returns a point by value

public:
	tPolyVtx			*mVtxCache;    // +0x04
	int					mVtxCacheSize;    // +0x08
	tPolyVtx			*mVtxCacheEnd;    // +0x0c HYPOTHESIS: the first of the 16 spare entries
	int					field_0x10;
	// HYPOTHESIS: indices into the cache, written two bytes apart and read three at a time.
	unsigned short		field_0x14[0x2a0];
	const tPoint3		*field_0x554;    // mSubmitVertices' second argument
	void				*field_0x558;    // 0x006abfb0's argument, read with a 0x24-byte stride
	// The constructor builds these seven with tMatrix's constructor (0x0069c250).
	tMatrix				field_0x55c;    // vfunction61, vfunction60
	tMatrix				field_0x5a0;
	tMatrix				field_0x5e4;
	tMatrix				field_0x628;    // vfunction56, vfunction55
	tMatrix				field_0x66c;
	tMatrix				field_0x6b0;
	tMatrix				field_0x6f4;    // vfunction59, vfunction58
	// MATCH-ONLY: the unit of the constructor (tView3DExt_006A9540.cpp) defines tView3DExt_typed_members
	// before its first include and sees the points and lights with the constructors 0x006a9c60
	// runs. The other units still read the same bytes as plain arrays.
#if defined( tView3DExt_typed_members )
	tPoint3				field_0x738;
	tPoint3				field_0x744;
	tPoint3				field_0x750;
#else
	float				field_0x738[3];    // vfunction36, starts as (1, 0, 0)
	float				field_0x744[3];
	float				field_0x750[3];
#endif
	float				field_0x75c;    // viewport, set from integers by vfunction17
	float				field_0x760;
	float				field_0x764;
	float				field_0x768;
	float				field_0x76c;
	float				field_0x770;
	int					field_0x774;    // vfunction5's argument
	// 0x40 lights of 0x40 bytes; the constructor calls a constructor that does nothing (0x006a9ea0).
	// +0x00 is the type, +0x28 a range.
#if defined( tView3DExt_typed_members )
	tGLLightDesc		field_0x778[0x40];
#else
	char				field_0x778[0x40][0x40];
#endif
	char				field_0x1778[0x40];    // vfunction39
	float				field_0x17b8[0x40][3];
	float				field_0x1ab8[0x40][3];
	float				field_0x1db8[0x40];    // 1 / range, set by vfunction33
	unsigned char		field_0x1eb8;   // mEnableLighting, mLightingEnabled
	int					field_0x1ebc;    // 6 or 7, vfunction23
	int					field_0x1ec0;
	int					field_0x1ec4;    // vfunction19
	int					field_0x1ec8;
	int					field_0x1ecc;    // 3..5, vfunction21
	char				field_0x1ed0;
	float				field_0x1ed4;    // vfunction45
	bool				field_0x1ed8;    // vfunction47
	unsigned char		field_0x1ed9;
	fn_006a9f20_Callback	field_0x1edc;    // vfunction13
	void				*field_0x1ee0;
	fn_006a9f20_Callback	field_0x1ee4;    // vfunction15
	void				*field_0x1ee8;
	tPrimitive			field_0x1eec;    // +0x1eec..+0x1f2b
	unsigned long		field_0x1f2c[8];    // counters, cleared by mResetCounts, read by mGetRawCountPoints..mGetTrueCountTris
};

// The vertex record's earlier placeholder name, which dmp3d/view3d/drawPoly.cpp,
// fn_006ABEB0.cpp and tView3DExt_006AD130.cpp still use.
typedef tView3DExt::tPolyVtx fn_006abe00_Vtx;
typedef char tView3DExt_tPolyVtx_size_is_0x40[ sizeof( tView3DExt::tPolyVtx ) == 0x40 ? 1 : -1 ];
typedef char tView3DExt_size_is_0x1f4c[ sizeof( tView3DExt ) == 0x1f4c ? 1 : -1 ];
typedef char tView3DExt_mVtxCache_is_0x4[ offsetof( tView3DExt, mVtxCache ) == 0x4 ? 1 : -1 ];
typedef char tView3DExt_field_0x14_is_0x14[ offsetof( tView3DExt, field_0x14 ) == 0x14 ? 1 : -1 ];
typedef char tView3DExt_field_0x55c_is_0x55c[ offsetof( tView3DExt, field_0x55c ) == 0x55c ? 1 : -1 ];
typedef char tView3DExt_field_0x6f4_is_0x6f4[ offsetof( tView3DExt, field_0x6f4 ) == 0x6f4 ? 1 : -1 ];
typedef char tView3DExt_field_0x738_is_0x738[ offsetof( tView3DExt, field_0x738 ) == 0x738 ? 1 : -1 ];
typedef char tView3DExt_field_0x774_is_0x774[ offsetof( tView3DExt, field_0x774 ) == 0x774 ? 1 : -1 ];
typedef char tView3DExt_field_0x778_is_0x778[ offsetof( tView3DExt, field_0x778 ) == 0x778 ? 1 : -1 ];
typedef char tView3DExt_field_0x1778_is_0x1778[ offsetof( tView3DExt, field_0x1778 ) == 0x1778 ? 1 : -1 ];
typedef char tView3DExt_field_0x1ab8_is_0x1ab8[ offsetof( tView3DExt, field_0x1ab8 ) == 0x1ab8 ? 1 : -1 ];
typedef char tView3DExt_field_0x1db8_is_0x1db8[ offsetof( tView3DExt, field_0x1db8 ) == 0x1db8 ? 1 : -1 ];
typedef char tView3DExt_field_0x1eb8_is_0x1eb8[ offsetof( tView3DExt, field_0x1eb8 ) == 0x1eb8 ? 1 : -1 ];
typedef char tView3DExt_field_0x1ed4_is_0x1ed4[ offsetof( tView3DExt, field_0x1ed4 ) == 0x1ed4 ? 1 : -1 ];
typedef char tView3DExt_field_0x1edc_is_0x1edc[ offsetof( tView3DExt, field_0x1edc ) == 0x1edc ? 1 : -1 ];
typedef char tView3DExt_field_0x1eec_is_0x1eec[ offsetof( tView3DExt, field_0x1eec ) == 0x1eec ? 1 : -1 ];
typedef char tView3DExt_field_0x1f2c_is_0x1f2c[ offsetof( tView3DExt, field_0x1f2c ) == 0x1f2c ? 1 : -1 ];

// HYPOTHESIS: tView3D's destructor is empty and inline; ~tView3DExt (0x006a9eb0) ends with only the
// base vtable store. It belongs after tView3D in tApp3dBase.h, which is outside this lane.
inline tView3D::~tView3D()
{
}

#endif
