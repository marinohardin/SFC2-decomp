// Unit:      unsorted/tSWView3D.cpp
// Functions: 0x0069f480 to 0x0069fdc0, 25 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <string.h>
#include "unsorted/tSWView3D.h"
#include "Tiger/tinifile.h"
#include "unsorted/tTexInfo.h"
#include "unsorted/tGLPixFmt.h"
#include "unsorted/tGLRectI.h"
#include "unsorted/tGLSurface.h"
#include "unsorted/tGLSurfMgr.h"
class tBasicFile;
tBasicFile *_NewBasicFileCRT();

static unsigned long kWhiteRGBA = 0xffffffff;    // HYPOTHESIS: the type; mInit reads it as a tGLRgbQuad
static unsigned long gNativeWhite;   // the same colour packed for the view's pixel format

// MATCH-ONLY: the original inlined tGLRectI::mHeight (0x006a2240) in mClear; tGLRectI.h only
// declares it.
static inline int RectHeight(const tGLRectI &rect)
{
	int height = rect.bottom - rect.top;
	return height < 0 ? 0 : height;
}

static inline bool RectIsEmpty(const tGLRectI &rect)
{
	return rect.left >= rect.right || rect.top >= rect.bottom;
}

// HYPOTHESIS: the device built by 0x006b3260 or 0x006b4fe0; only the slots 0x0069f510 calls are
// named (slot 5 takes a callback and a value, slots 9 and 2 are called when this function made it).
class fn_0069f510_Device {
public:
	virtual void v0();
	virtual void v1();
	virtual void *v2();
	virtual void v3();
	virtual void v4();
	virtual bool v5(unsigned char (*)(int, int, int, void *), void *);
	virtual void v6();
	virtual void v7();
	virtual void v8();
	virtual void v9();
	virtual void v10();
	virtual void *v11();
};

extern int g_00c7c10c;
unsigned char fn_0069f5d0(int, int, int, void *);
tGLSurfMgr *dmpCreateGDISurfMgr();
tGLSurfMgr *dmpCreateDDSurfMgr();

// The original expands this in mInit; the game's own copy is at 0x004b65af.
inline unsigned long tGLPixFmt::operator()( const tGLRgbQuad& color ) const
{
	return ( ( color.field_0x02 >> field_0004[0].field_0004 ) << field_0004[0].field_0008 ) |
		( ( color.field_0x01 >> field_0004[1].field_0004 ) << field_0004[1].field_0008 ) |
		( ( color.field_0x00 >> field_0004[2].field_0004 ) << field_0004[2].field_0008 ) |
		( ( color.field_0x03 >> field_0004[3].field_0004 ) << field_0004[3].field_0008 );
}

// Expanded in mEnumDispModes and mInit. The DirectDraw manager, unless QSDEBUG.INI asks for the
// other one or DirectDraw fails.
inline tGLSurfMgr *GetSurfaceManager()
{
	static const char *kINIFilename = "QSDEBUG.INI";
	static const char *kStrSection = "Software3D";
	bool debug = false;
	tINIFile *ini = tINIFile::mNewINIFile(kINIFilename, _NewBasicFileCRT);
	if (ini) {
		tINISection *section = ini->mGetSection(kStrSection, 0);
		if (section) {
			unsigned long value = section->mGetInt32u("debug", 0xffffffff);
			if (value != 0xffffffff && value > 0)
				debug = true;
		}
		ini->mRelease();
	}
	tGLSurfMgr *made = 0;
	if (!(ini && debug))
		made = dmpCreateDDSurfMgr();
	return made ? made : dmpCreateGDISurfMgr();
}

// FUNCTION: STARFLEETOP 0x0069f3b0
tSWView3D::tSWView3D()
	: field_5f6c((tGLPixFmt::ePixFmtID)2)
{
	field_1f5c = 0;
	field_1f60 = 0;
	field_1f64 = 0;
	field_1f68 = 0;
	memset(field_1f6c, 0, sizeof(field_1f6c));
	field_5fc5 = true;
	field_5fc6 = true;
	field_5fa8 = 0;
	field_5fac = 0;
	field_5fb0 = 0;
	field_5fb4 = 0;
	field_5fb8 = 0;
	field_5fbc = 0;
	field_5fc0 = 0;
	field_5fc4 = false;
	field_0x1ed8 = 0;
}

// FUNCTION: STARFLEETOP 0x0069f480
tGLSurfMgr *tSWView3D::mGetSurfMgr()
{
	return (tGLSurfMgr *)field_1f68;
}

// FUNCTION: STARFLEETOP 0x0069f490
// FUNCTION: STARFLEETOP 0x0069f4b0
tSWView3D::~tSWView3D()
{
	tSWView3D::mDone();
}

// FUNCTION: STARFLEETOP 0x0069f510
unsigned char tSWView3D::mEnumDispModes(fn_0069f510_Callback a, void *b)
{
	fn_0069f510_Device *device = (fn_0069f510_Device *)field_1f68;
	bool created = false;
	if (!device) {
		created = true;
		device = (fn_0069f510_Device *)GetSurfaceManager();
		if (!device)
			return false;
	}
	g_00c7c10c = (int)a;
	bool result = device->v5(fn_0069f5d0, b);
	if (created) {
		device->v9();
		device->v2();
	}
	return result;
}

// Passes on only the 16 bit modes, to mEnumDispModes' callback.
// FUNCTION: STARFLEETOP 0x0069f5d0
unsigned char fn_0069f5d0(int width, int height, int depth, void *data)
{
	if (depth == 16)
		return ((fn_0069f510_Callback)g_00c7c10c)(width, height, data);
	return true;
}

// FUNCTION: STARFLEETOP 0x0069f600
unsigned char tSWView3D::mInit(void *a, void *b, int c, int d, const tGLRectI *rect, unsigned char f, unsigned char g)
{
	field_1f68 = GetSurfaceManager();
	if (!field_1f68)
		return false;

	mInitExt();
	field_1f60 = (int)a;
	field_1f64 = (int)b;
	field_1f5c = 0;

	unsigned char ok;
	if (g) {
		ok = ((tGLSurfMgr *)field_1f68)->mInitFullScreenFlipping(16, c, d, a, b, 2);
		if (!ok)
			ok = ((tGLSurfMgr *)field_1f68)->mInitFullScreenBitBlt(16, c, d, c, d, a, b);
	} else {
		ok = ((tGLSurfMgr *)field_1f68)->mInitWindowed(16, c, d, a, b);
	}
	if (!ok) {
		((tGLSurfMgr *)field_1f68)->mDone();
		field_1f68 = ((tGLSurfMgr *)field_1f68)->mDispose();
		return false;
	}

	int width = rect->right - rect->left;
	int height = rect->bottom - rect->top;
	mSetViewport(width < 0 ? 0 : width, height < 0 ? 0 : height, rect->left, rect->top);

	if (f) {
		field_5fb8 = c;
		field_5fbc = d;
		field_5fc0 = c * 2;
		field_5fb4 = new unsigned short[c * d];
		if (!field_5fb4) {
			mDone();
			return false;
		}
	}

	mSetPixelFormat(((tGLSurfMgr *)field_1f68)->mGetBackBuffer()->mGetPixFmt());
	gNativeWhite = field_5f6c((const tGLRgbQuad &)kWhiteRGBA);
	field_5fc4 = false;
	field_0x1ed8 = false;
	field_5fc5 = true;
	field_5fc6 = true;
	return true;
}

// FUNCTION: STARFLEETOP 0x0069f850
unsigned char tSWView3D::mInitFullscreen(void *a, void *b, int c, int d, const tGLRectI *rect, unsigned char f)
{
	// HYPOTHESIS: the rectangle is a tGLRectI in the original.
	int local[4];
	if (!rect) {
		rect = (const tGLRectI *)local;
		local[0] = 0;
		local[1] = 0;
		local[2] = c;
		local[3] = d;
	}
	return mInit(a, b, c, d, rect, f, true);
}

int GetWindowWidth(void *);
int GetWindowHeight(void *);

// FUNCTION: STARFLEETOP 0x0069f8a0
unsigned char tSWView3D::mInitWindowed(void *a, void *b, const tGLRectI *rect, unsigned char f)
{
	int w = GetWindowWidth(a);
	int h = GetWindowHeight(a);
	int local[4];
	if (!rect) {
		rect = (const tGLRectI *)local;
		local[0] = 0;
		local[1] = 0;
		local[2] = w;
		local[3] = h;
	}
	return mInit(a, b, w, h, rect, f, false);
}

// FUNCTION: STARFLEETOP 0x0069f900
unsigned char tSWView3D::mDone()
{
	tView3DExt::mDone();
	if (field_5fb4) {
		delete field_5fb4;
		field_5fb4 = 0;
		field_5fb8 = 0;
		field_5fbc = 0;
		field_5fc0 = 0;
	}
	for (int i = 0; i < 0x1000; i++) {
		if (field_1f6c[i]) {
			delete field_1f6c[i];
			field_1f6c[i] = 0;
		}
	}
	if (field_1f68) {
		((fn_0069f510_Device *)field_1f68)->v9();
		field_1f68 = ((fn_0069f510_Device *)field_1f68)->v2();
	}
	field_5fa8 = 0;
	field_5fac = 0;
	field_5fb0 = 0;
	return true;
}

// HYPOTHESIS: the surface objects behind field_5fa8; only the slots 0x0069f990 calls are named.
class fn_0069f990_Surface {
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	virtual void v6();
	virtual bool v7();
	virtual bool v8();
	virtual void *v9();
	virtual void *v10();
	virtual unsigned char *v11();
};

// FUNCTION: STARFLEETOP 0x0069f990
unsigned char tSWView3D::mBeginScene()
{
	field_5fa8 = ((fn_0069f510_Device *)field_1f68)->v11();
	if (field_0x1edc)
		((void (*)(void *, void *))field_0x1edc)(field_5fa8, field_0x1ee0);
	if (field_5fa8) {
		if (((fn_0069f990_Surface *)field_5fa8)->v7()) {
			field_5fac = (int)((fn_0069f990_Surface *)field_5fa8)->v10();
			field_5fb0 = ((fn_0069f990_Surface *)field_5fa8)->v11();
		} else {
			field_5fac = 0;
			field_5fb0 = 0;
		}
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x0069fa10
unsigned char tSWView3D::mEndScene()
{
	void *surface = ((fn_0069f510_Device *)field_1f68)->v11();
	if (field_0x1ee4)
		((void (*)(void *, void *))field_0x1ee4)(surface, field_0x1ee8);
	if (surface)
		return ((fn_0069f990_Surface *)surface)->v8();
	return false;
}

// FUNCTION: STARFLEETOP 0x0069fa50
unsigned int tSWView3D::mSetPolygonMode(unsigned int)
{
	return 10;
}

// FUNCTION: STARFLEETOP 0x0069fa60
unsigned int tSWView3D::mGetPolygonMode()
{
	return 10;
}

// FUNCTION: STARFLEETOP 0x0069fa70
void tSWView3D::mSetViewport(int a, int b, int c, int d)
{
	tView3DExt::mSetViewport(a, b, c, d);
	field_1f50 = d;
	field_1f4c = c;
	field_1f54 = a + c;
	field_1f58 = b + d;
}

// FUNCTION: STARFLEETOP 0x0069fac0
const char *tSWView3D::mGetView3DName()
{
	return "Software View3D";
}

// FUNCTION: STARFLEETOP 0x0069fad0
unsigned long tSWView3D::mGetCaps()
{
	unsigned long result = 0xe;
	if (field_5fb4)
		result = 0x1f;
	return result;
}

// FUNCTION: STARFLEETOP 0x0069faf0
unsigned char tSWView3D::mSetClearColor(tGLRgbQuad color)
{
	return mSetClearColor(color.field_0x02, color.field_0x01, color.field_0x00);
}

// FUNCTION: STARFLEETOP 0x0069fb10
unsigned char tSWView3D::mSetClearColor(unsigned char r, unsigned char g, unsigned char b)
{
	unsigned short r16 = r;
	unsigned short g16 = g;
	unsigned short b16 = b;
	field_1f5c = (((r16 & 0xfff8) << 5 | (g16 & 0xfff8)) << 2) | (unsigned short)(b16 >> 3);
	return true;
}

// FUNCTION: STARFLEETOP 0x0069fb50
unsigned char tSWView3D::mClear(unsigned char e, unsigned char f)
{
	int width = (int)field_0x764;
	int height = (int)field_0x768;
	return mClear(0, 0, width, height, e, f);
}

// FUNCTION: STARFLEETOP 0x0069fb90
unsigned char tSWView3D::mClear(int a, int b, int c, int d, unsigned char e, unsigned char f)
{
	tGLRectI rect;
	rect.left = field_1f4c + a;
	rect.top = field_1f50 + b;
	rect.right = field_1f4c + c;
	rect.bottom = field_1f50 + d;
	// HYPOTHESIS: the four words at +0x1f4c are one tGLRectI; the header declares them singly.
	const tGLRectI &clip = *(const tGLRectI *)&field_1f4c;
	if (rect.left < clip.left)
		rect.left = clip.left;
	if (rect.top < clip.top)
		rect.top = clip.top;
	if (rect.right > clip.right)
		rect.right = clip.right;
	if (rect.bottom > clip.bottom)
		rect.bottom = clip.bottom;
	if (RectIsEmpty(rect))
		return false;

	if (e && field_1f68)
		((tGLSurfMgr *)field_1f68)->mGetBackBuffer()->mFillRect(field_1f5c, &rect);
	if (f && field_5fb4) {
		unsigned char *p = (unsigned char *)(field_5fb4 + (field_5fb8 * rect.top + rect.left));
		int pitch = field_5fc0;
		int rows = RectHeight(rect);
		while (rows > 0) {
			memset(p, 0, pitch);
			p += pitch;
			rows--;
		}
	}
	return true;
}

// FUNCTION: STARFLEETOP 0x0069fcc0
unsigned char tSWView3D::mFlip()
{
	if (field_1f68)
		return ((tGLSurfMgr *)field_1f68)->mSwapBuffers(0);
	return 0;
}

extern int g_00c7c114;    // the references to fMaster

// FUNCTION: STARFLEETOP 0x0069fce0
void tSWView3D::vfunction7()
{
	++g_00c7c114;
}

// FUNCTION: STARFLEETOP 0x0069fcf0
void *tSWView3D::mDispose()
{
	if (--g_00c7c114 >= 0 && g_00c7c114 == 0) {
		if (fMaster) {
			delete fMaster;
			fMaster = 0;
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0069fd20
tView3D *dmpGetSWView3D()
{
	if (!tSWView3D::fMaster)
		tSWView3D::fMaster = new tSWView3D;
	if (tSWView3D::fMaster)
		tSWView3D::fMaster->vfunction7();
	return tSWView3D::fMaster;
}

// FUNCTION: STARFLEETOP 0x0069fdc0
unsigned long tSWView3D::mGetSrcBlendCaps()
{
	return 2;
}

// FUNCTION: STARFLEETOP 0x0069fde0
unsigned char tSWView3D::mAlphaTestEnable(unsigned char param_1)
{
	bool old = field_5fc4;
	field_5fc4 = param_1 ? true : false;    // HYPOTHESIS: the original tests the argument again, as tView3DExt::mEnableGlobalBlend does
	return old;
}

// FUNCTION: STARFLEETOP 0x0069fe00
unsigned char tSWView3D::mEnableZWriteAndTest(unsigned char param_1)
{
	field_5fc5 = param_1 ? true : false;
	field_5fc6 = param_1 ? true : false;
	return true;
}

// FUNCTION: STARFLEETOP 0x0069fe20
unsigned char tSWView3D::mEnableZWrite(unsigned char param_1)
{
	field_5fc5 = param_1 ? true : false;
	return true;
}

// FUNCTION: STARFLEETOP 0x0069fe40
unsigned char tSWView3D::mEnableZTest(unsigned char param_1)
{
	field_5fc6 = param_1 ? true : false;
	return true;
}

// FUNCTION: STARFLEETOP 0x006b2230
unsigned char tSWView3D::mEnumTextureFormats(unsigned char (*callback)(const tGLPixFmt &, void *), void *context)
{
	tGLPixFmt format((tGLPixFmt::ePixFmtID)1);
	callback(format, context);
	return true;
}

// HYPOTHESIS: the surface's vtable, as 0x006b23c0 reads it (tBmpSurf declares no virtuals yet).
class fn_006b23c0_Info {
public:
	char pad[0x34];
	int mode;
};

class fn_006b23c0_Rect {
public:
	int left;
	int top;
	int right;
	int bottom;
};

class fn_006b23c0_Surf {
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual fn_006b23c0_Info *GetInfo();
	virtual fn_006b23c0_Rect *GetRect();
	virtual void v5();
	virtual void v6();
	virtual bool IsLocked();
	virtual int v8();
	virtual void v9();
	virtual int GetPitch();
	virtual unsigned char *GetBits();
	virtual void v12();
	virtual void v13();
	virtual int GetFlag();
};

// HYPOTHESIS: the tTexInfo fields this reads (+0x6c pitch, +0x74 bits, +0x64 and +0x65 flags).
class fn_006b23c0_Tex {
public:
	char pad[0x64];
	char flag64;
	char flag65;
	char pad2[6];
	int pitch;
	int pad3;
	unsigned char *bits;
};

// FUNCTION: STARFLEETOP 0x006b23c0
unsigned char tSWView3D::mLoadTexture(int handle, tGLSurface &surf, unsigned char c1, unsigned long c2)
{
	fn_006b23c0_Surf *s = (fn_006b23c0_Surf *)&surf;
	if (handle > 0 && handle <= 0x1000) {
		fn_006b23c0_Rect *r = s->GetRect();
		unsigned int w = ((r->right - r->left < 0) - 1) & (r->right - r->left);
		r = s->GetRect();
		unsigned int h = ((r->bottom - r->top < 0) - 1) & (r->bottom - r->top);
		fn_006b23c0_Info *info = s->GetInfo();
		unsigned int flag = s->GetFlag();
		if (info->mode == 1 && flag) {
			fn_006b23c0_Tex *t = (fn_006b23c0_Tex *)vfunction83(handle, info, w, h, flag);
			if (t && s->IsLocked()) {
				int srcPitch = s->GetPitch();
				int dstPitch = t->pitch;
				unsigned char *dst = t->bits + (h - 1) * dstPitch;
				unsigned char *src = s->GetBits();
				if ((int)h > 0) {
					int y = h;
					do {
						memcpy(dst, src, w);
						dst -= dstPitch;
						src += srcPitch;
						y--;
					} while (y != 0);
				}
				s->v8();
				t->flag64 = (char)c1;
				t->flag65 = (char)c2;
				return true;
			}
		}
	}
	return false;
}
