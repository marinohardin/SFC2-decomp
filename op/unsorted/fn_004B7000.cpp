#include <windows.h>
#include <stdlib.h>
#include "Tiger/tUniFont.h"
#include "Tiger/tFontmgr.h"
#include "unsorted/tState_Tactical.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntity.h"
#include "unsorted/tObject_00918888.h"
#include "unsorted/tIndividualShipSystem.h"

extern int g_009186bc;

using namespace tState_Namespace_Tactical;

// HYPOTHESIS: the 32-bit colour slot 17 of the surface below takes; only its four bytes are known.
struct fn_004b723e_Color {
	fn_004b723e_Color(unsigned char a0, unsigned char a1, unsigned char a2, unsigned char a3)
		: field_0(a0), field_1(a1), field_2(a2), field_3(a3) {}
	unsigned char field_0;
	unsigned char field_1;
	unsigned char field_2;
	unsigned char field_3;
};

// HYPOTHESIS: a 16-bit pixel surface; slot 10 (+0x28) returns the row pitch in bytes and
// slot 11 (+0x2c) the pixels, as tSWView3D::vfunction85 (0x006b23c0) reads them. Probably
// tBmpSurf, whose header declares no virtuals yet. Slot 4 (+0x10) returns its rectangle, as
// fn_0040164c reads it, and slot 17 (+0x44) turns a 32-bit colour into a pixel (0x004b723e).
class fn_004b70ac_Surface {
public:
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual const RECT *vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual void vfunction10();
	virtual int vfunction11();
	virtual unsigned char *vfunction12();
	virtual void vfunction13();
	virtual void vfunction14();
	virtual void vfunction15();
	virtual void vfunction16();
	virtual void vfunction17();
	virtual unsigned short vfunction18(const fn_004b723e_Color *color);
};

// Draws the one-pixel outline of a rectangle in a 16-bit colour. The colour is loaded as a
// dword, so the parameter is int-sized.
// FUNCTION: STARFLEETOP 0x004b70ac
void fn_004b70ac(fn_004b70ac_Surface *surface, int color, RECT *rect)
{
	int height = rect->bottom - rect->top >= 0 ? rect->bottom - rect->top : 0;
	int width = rect->right - rect->left >= 0 ? rect->right - rect->left : 0;
	int pitch = surface->vfunction11();
	unsigned char *bits = surface->vfunction12();
	if (bits) {
		unsigned char *row = bits + rect->top * pitch;
		unsigned short *top = (unsigned short *)(row + rect->left * 2);
		unsigned short *bottom = (unsigned short *)(bits + (rect->bottom - 1) * pitch + rect->left * 2);
		for (; width > 0; width--) {
			*top++ = (unsigned short)color;
			*bottom++ = (unsigned short)color;
		}
		unsigned short *left = (unsigned short *)row + rect->left;
		unsigned short *right = (unsigned short *)row + rect->right - 1;
		for (; height > 0; height--) {
			*left = (unsigned short)color;
			left = (unsigned short *)((unsigned char *)left + pitch);
			*right = (unsigned short)color;
			right = (unsigned short *)((unsigned char *)right + pitch);
		}
	}
}

// HYPOTHESIS: the font object at 0x00919f60 has no recovered name.
extern tUniFont g_00919f60;

// Measures a string in that font: zero origin, summed glyph widths, one line high.
// A member that ignores this: slot 5 of tState_Tactical (0x004b66a8) loads ecx for the call.
// FUNCTION: STARFLEETOP 0x004b7161
void tState_Tactical::fn_004b7161(const char *text, RECT *rect)
{
	rect->top = 0;
	rect->bottom = g_00919f60.mGetFontHeight(*text);
	rect->left = 0;
	rect->right = 0;
	unsigned short ch;
	while ((ch = (unsigned char)*text++) != 0) {
		const tCharInfo *info = g_00919f60.mGetCharInfo(ch);
		if (info) {
			rect->right += info->field_4;
		}
	}
}

// Shifts a rectangle (left, top, right, bottom) so that it lies inside field_1f0, keeping its
// size: first against the top-left corner, then against the bottom-right one.
// HYPOTHESIS: a member of tState_Tactical; the class owns the rectangle at +0x1f0, and no
// caller is known.
// FUNCTION: STARFLEETOP 0x004b71af
void tState_Tactical::fn_004b71af(int *rect)
{
	int d = field_1f0[0] - rect[0];
	if (d > 0) {
		rect[0] += d;
		rect[2] += d;
	}
	d = field_1f0[1] - rect[1];
	if (d > 0) {
		rect[1] += d;
		rect[3] += d;
	}
	d = field_1f0[2] - rect[2];
	if (d < 0) {
		rect[0] += d;
		rect[2] += d;
	}
	d = field_1f0[3] - rect[3];
	if (d < 0) {
		rect[1] += d;
		rect[3] += d;
	}
}

extern tEntityMgr g_008e1060;

// Keeps field_484 on an entity: the player's own one, else the entity field_484 names.
// HYPOTHESIS: field_484 holds an entity's tID; the entity is returned, since the original keeps
// eax untouched up to the ret.
// FUNCTION: STARFLEETOP 0x004b720d
tEntity *tState_Tactical::fn_004b720d()
{
	tEntity *entity = g_008e1060.mGetPlayersControledEntity();
	if (entity != 0 || (entity = g_008e1060.fn_00424a37(field_484)) != 0)
		field_484 = entity->fID;
	return entity;
}

class fn_0040163a_Object;
int __fastcall fn_0040164c(fn_0040163a_Object *object);	// a surface's height

// HYPOTHESIS: a table of 256 pixels, the flag that says it is filled, and the flag that
// alternates between the two line patterns.
extern unsigned short g_00919bb8[256];
extern bool g_00919fc5;
extern bool g_00919fc6;

namespace tState_Namespace_Tactical
{

// Fills a 16-bit surface with lines whose colour fades with the distance from the horizon: one
// pixel in three on one line, the two others on the next, in turn; the pattern flag carries
// over to the next call.
// HYPOTHESIS: a member of tState_Tactical: it transforms by the matrix at +0x2d8, field_2d8.
// FUNCTION: STARFLEETOP 0x004b723e
void tState_Tactical::fn_004b723e(fn_004b70ac_Surface *surface)
{
	if (!g_00967af4->vfunction4())
		return;
	RECT rect = *surface->vfunction5();
	unsigned int pitch = surface->vfunction11();
	unsigned int width = pitch / 2;
	unsigned short *row = (unsigned short *)surface->vfunction12();
	if (!row)
		return;
	int remaining = fn_0040164c((fn_0040163a_Object *)surface) * pitch / 2;

	// HYPOTHESIS: the object at 0x00918888 is the camera manager; slot 5 returns a point's address.
	tPoint3 point;
	((tCameraMgr *)gObject_00918888)->vfunction7(&point);
	point -= *(const tPoint3 *)((tCameraMgr *)gObject_00918888)->vfunction6();
	point.mNormalize();
	point *= 10000000.0f;
	point.z = 0.0f;
	tPoint4 screen;
	field_2d8.mTransform(screen, point);
	float scale = 1.0f / screen.w;
	screen.x *= scale;
	screen.y *= scale;

	if (!g_00919fc5) {
		for (int i = 0; i < 256; i++) {
			fn_004b723e_Color color(0xff, i, i, 0xff);
			g_00919bb8[i] = surface->vfunction18(&color);
		}
		g_00919fc5 = true;
	}

	int horizon = (int)screen.y;
	for (int y = rect.top; y < rect.bottom; y++) {
		if (remaining <= 0)
			break;
		int distance = abs(horizon - y);
		if (distance >= 256)
			distance = 255;
		unsigned short pixel = g_00919bb8[255 - distance];
		if (g_00919fc6) {
			for (int x = rect.left; x < rect.right; x += 3)
				row[x] = pixel;
		} else {
			for (int x = rect.left; x < rect.right - 2; x += 3) {
				row[x + 1] = pixel;
				row[x + 2] = pixel;
			}
		}
		g_00919fc6 = !g_00919fc6;
		remaining -= width;
		row += width;
	}
}

// fn_004afbeb stores the entity key followed by a tPoint4, for a total of
// five words. fn_004ba05b calls it on field_44c for off-screen entities.
// HYPOTHESIS: the draw routine reads the same tactical object, and
// receives 32 bytes on the stack including a copy of the camera position.
// Its return value is the selected element, or null.
int *__fastcall fn_004b7509(tState_Tactical *state, int,
	tGLSurface *surface, tEntity *entity, int *entry,
	tPoint3 camera, tEntity *player, int selected);

// MATCH-ONLY: follow ArrayAppend in fn_004B9000.cpp. ECX carries the object,
// neither caller initializes EDX, and the callee does not use its incoming value.
typedef int *(tState_Tactical::*fn_004b7430_Draw)(
	tGLSurface *, tEntity *, int *, tPoint3, tEntity *, int);
// FUNCTION: STARFLEETOP 0x004b7430
void tState_Tactical::fn_004b7430(tGLSurface *surface)
{
	int *last = 0;
	if (g_009186bc <= 0)
		return;
	tEntity *player = fn_004b720d();
	if (!player)
		return;
	tPoint3 camera;
	if (!((tCameraMgr *)gObject_00918888)->vfunction7(&camera))
		return;
	union
	{
		int *(__fastcall *entry)(tState_Tactical *, int,
			tGLSurface *, tEntity *, int *, tPoint3, tEntity *, int);
		fn_004b7430_Draw member;
	} draw;
	draw.entry = fn_004b7509;
	int count = *(int *)&field_44c.m_data[4];
	// MATCH-ONLY: the array base is observed before testing the count.
	int *contacts = *(int *const volatile *)&field_44c.m_data[0];
	if (count > 0)
	{
		int *entry = contacts;
		// MATCH-ONLY: preserve the read of the cursor before the camera copy.
		int *const volatile &current = entry;
		for (int remaining = count; remaining; --remaining, entry += 5)
		{
			tEntity *entity = (tEntity *)*current;
			if (entity->fClassification & 1)
			{
				int *drawn =
					(this->*draw.member)(surface, entity, entry, camera, player, 0);
				if (drawn)
					last = drawn;
			}
		}
	}
	if (last)
	{
		tEntity *physical = (tEntity *)g_008e1060.fn_00424a24((tEntity *)*last);
		(this->*draw.member)(surface, physical, last, camera, player, 1);
		field_48d = 1;
	}
	else
		field_48d = 0;
}

}	// namespace tState_Namespace_Tactical

// fn_004b7f9e_Rect is declared in unsorted/tState_Tactical.h.









// Grows this rectangle to cover the one given.
// FUNCTION: STARFLEETOP 0x004b7f9e
void fn_004b7f9e_Rect::fn_004b7f9e(const fn_004b7f9e_Rect *other)
{
	if (other->left < left)
		left = other->left;
	if (other->top < top)
		top = other->top;
	if (other->right > right)
		right = other->right;
	if (other->bottom > bottom)
		bottom = other->bottom;
}

// Clips the edge from b to a against the plane where component [axis] equals k times w,
// leaving the intersection in b.
// FUNCTION: STARFLEETOP 0x004b7fce
void fn_004b7fce(float *a, float *b, int axis, float k)
{
	float db = b[axis] - k * b[3];
	float t = db / (db - (a[axis] - k * a[3]));
	b[0] = (a[0] - b[0]) * t + b[0];
	b[1] = (a[1] - b[1]) * t + b[1];
	b[2] = (a[2] - b[2]) * t + b[2];
	b[3] = (a[3] - b[3]) * t + b[3];
}
