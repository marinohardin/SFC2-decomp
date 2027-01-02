#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include "Tiger/tUniFont.h"
#include "Tiger/tFontmgr.h"
#include "Tiger/tstring.h"
#include "Tiger/tstringtag.h"
struct fn_004b7509_Entry;
#define TSTATE_TACTICAL_FN_004B7509	// MATCH-ONLY: declares the member this unit defines
#include "unsorted/tState_Tactical.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tObject_00918888.h"
#include "unsorted/tObject_0090be60.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tBitmapFontEx.h"
#include "unsorted/tGLDC.h"
#include "unsorted/tGLRectI.h"
#include "unsorted/tGLSurface.h"
#include "unsorted/tNetControl.h"
#include "unsorted/c_0043127f_node.h"
#include "unsorted/fn_00919f00_object.h"

// Draws a text in a surface, or measures it (declared as in unsorted/tListBox_Base.h).
void fn_005381a3( int a, tBitmapFontEx *font, int width, int x, int y, int color, int style, int b, unsigned short *text, int length, RECT *clip, int c, int d );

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

}	// namespace tState_Namespace_Tactical

extern int g_009186bc;
extern unsigned char g_009186c4;

void fn_004b6f40(tEntity *entity, tString &name);
void fn_004b7fce(float *a, float *b, int axis, float k);
void fn_004b802d(tGLSurface *surface,tEntity *entity, const RECT *bounds, const tGLRgbQuad *color);
void fn_004cbd87(const char *spec, int index, tString &result);
tBitmapFontEx *fn_005380dd();
tBitmapFontEx *fn_005380e3(const char *name);
void __fastcall fn_004afac9(void *self, int, const tPoint4 *head, int c);

// MATCH-ONLY: 0x004afac9 is claimed as a free __fastcall function with a dummy edx argument, which
// would load edx here; the original calls it as a member of the array.
typedef void (fn_004afa40_Array::*tAppendRect)(const tPoint4 *rect, int id);
static inline tAppendRect AppendRect(void (__fastcall *function)(void *, int, const tPoint4 *, int))
{
	union
	{
		void (__fastcall *function)(void *, int, const tPoint4 *, int);
		tAppendRect member;
	} append;
	append.function = function;
	return append.member;
}

// 1.5 * 2^23: adding it rounds a float and leaves the integer in the low mantissa bits.
static const float kFloatToInt = 12582912.0f;	// 0x007a1678

// HYPOTHESIS: inline helpers for a rectangle, as in unsorted/fn_004B6642.cpp.
static inline int InlineWidth(const RECT &rect)
{
	int width = rect.right - rect.left;
	return width >= 0 ? width : 0;
}

static inline RECT InlineRect(int x, int y, int width, int height)
{
	RECT rect;
	rect.left = x;
	rect.right = x + width;
	rect.top = y;
	rect.bottom = y + height;
	return rect;
}

// An entity out of view and its screen point: an element of tState_Tactical's field_44c, as
// 0x004afbeb appends it.
struct fn_004b7509_Entry
{
	tEntity *field_00;
	tPoint4 field_04;
};

namespace tState_Namespace_Tactical
{

// Draws the markers of the entities out of view whose classification has bit 0 set, then once more,
// with detail 1, that of the last entry 0x004b7509 returned; field_48d says whether there was one.
// FUNCTION: STARFLEETOP 0x004b7430
void tState_Tactical::fn_004b7430(tGLSurface *surface)
{
	if (g_009186bc <= 0)
		return;
	tEntity *own = fn_004b720d();
	if (!own)
		return;
	tPoint3 point;
	if (!((tCameraMgr *)gObject_00918888)->vfunction7(&point))
		return;
	int count = ((int *)&field_44c)[1];
	fn_004b7509_Entry *entries = *(fn_004b7509_Entry **)&field_44c;
	fn_004b7509_Entry *found = NULL;
	for (int i = 0; i < count; i++) {
		tEntity *entity = entries[i].field_00;
		if (entity->fClassification & 1) {
			fn_004b7509_Entry *result = fn_004b7509(surface, entity, &entries[i], point, own, 0);
			if (result)
				found = result;
		}
	}
	if (found) {
		tEntity *entity = found->field_00;
		tEntity *physical = (tEntity *)g_008e1060.fn_00424a24(entity);
		fn_004b7509(surface, physical, found, point, own, 1);
		field_48d = true;
	} else {
		field_48d = false;
	}
}

// Draws the marker of an entity that is out of view, where the line from the point given to the
// entity leaves the view: an icon with a bar and the entity's type, and beside it the distance and
// the speed. Returns the entry when its entity is the one 0x004ad89d reports, else none.
// HYPOTHESIS: the parameter types, from their uses; own is the player's entity.
// FUNCTION: STARFLEETOP 0x004b7509
fn_004b7509_Entry *tState_Tactical::fn_004b7509(tGLSurface *surface, tEntity *entity, fn_004b7509_Entry *entry, tPoint3 point, tEntity *own, int detail)
{
	tGLDC dc;
	dc.mSetSurface(surface);
	dc.mSetClipRect(*(const tGLRectI *)field_1f0);
	dc.mFont().mSetFont((eTypeface)0xcb, (eFontStyle)1, (ePointSize)10);
	dc.mEnableOpaqueBkgnd(0);
	dc.mSetTextAlign(0);
	tPoint3 pos = own->fCurrPos;
	float radius = own->vfunction14();
	tPoint4 center;
	field_2d8.mTransform(center, point);
	float left = (float)field_1f0[0];
	float top = (float)field_1f0[1];
	float right = (float)field_1f0[2];
	float bottom = (float)field_1f0[3];
	tPoint4 edge = entry->field_04;
	if (-edge.w > edge.z)
		fn_004b7fce(&center.x, &edge.x, 2, -1.0f);
	if (edge.z > edge.w)
		fn_004b7fce(&center.x, &edge.x, 2, 1.0f);
	if (edge.w * left > edge.x)
		fn_004b7fce(&center.x, &edge.x, 0, left);
	if (edge.w * right < edge.x)
		fn_004b7fce(&center.x, &edge.x, 0, right);
	if (edge.w * top > edge.y)
		fn_004b7fce(&center.x, &edge.x, 1, top);
	if (edge.w * bottom < edge.y)
		fn_004b7fce(&center.x, &edge.x, 1, bottom);
	float scale = 1.0f / edge.w;
	edge.x *= scale;
	edge.y *= scale;
	RECT box;
	float roundX = kFloatToInt + edge.x;
	float roundY = kFloatToInt + edge.y;
	int x = *(short *)&roundX;
	int y = *(short *)&roundY;
	box.left = x - 21;
	box.top = y - 12;
	box.right = box.left + 43;
	box.bottom = box.top + 25;
	fn_004b71af((int *)&box);

	float distance = (entity->fCurrPos - pos).mLength();
	float speed = 0.0f;
	tPhysicalEntity *physical = (tPhysicalEntity *)g_008e1060.fn_00424a24(entity);
	if (physical)
		speed = physical->vfunction63() * 0.1f;
	distance = distance - entity->vfunction14() - radius;
	if (distance < 0.0f)
		distance = 0.0f;
	distance *= 0.1f;
	char number[128];
	number[0] = 0;
	tString text = "";
	tString value = "";
	tString unit = "";
	if (!field_48d || detail > 0) {
		if (speed != 0.0f && (g_009186bc == 2 || detail > 0)) {
			text = "";
			sprintf(number, "%.2f, ", distance);
			value = number;
			text = text + value;
			tStringGroupTag *tags = new tStringGroupTag("HUDText");
			if (tags) {
				unit = tags->mGetString(0);
				delete tags;
			}
			text = text + unit;
			sprintf(number, " %.1f", speed);
			value = number;
			text = text + value;
		} else {
			sprintf(number, "%.2fk", distance);
			text = number;
		}
	}
	RECT numberRect;
	fn_004b7161(text.mCharStr(), &numberRect);
	int height = numberRect.bottom - numberRect.top;
	if (height < 0)
		height = 0;

	tString name;
	fn_004b6f40(entity, name);
	c_0043127f_node *node = NULL;
	int id = entity->fID;
	// The original leaves it unset when a network game has no player for the entity.
	int kind;
	if (gObject_0092deb4->vfunction57()) {
		node = gNetControl.fn_004314f5(g_008e1060.fn_0042370f(id));
		if (node) {
			kind = node->field_70;
			if (kind >= 6)
				kind = 0;
		}
	} else {
		int *team = (int *)gObject_0090be60->fn_00426f1a(entity->fTeam);
		if (team) {
			kind = team[0xe4 / 4];
		} else {
			tEntityShip *ship = (tEntityShip *)g_008e1060.fn_004249c0(own);
			if (ship)
				kind = ship->field_86c;
			else
				kind = 0;
		}
	}
	tString full;
	char *playerName;
	if (node && (playerName = node->field_4) != NULL && strlen(playerName) > 0) {
		full = playerName;
		{
			tStringGroupTag *tags = new tStringGroupTag("HUDText");
			tString separator;
			if (tags) {
				separator = tags->mGetString(8);
				delete tags;
			}
			full = full + separator;
		}
		full = full + name;
	} else {
		// MATCH-ONLY: the two branches end alike, as in 0x004b69d7: VC6 merges them, but counts the
		// uses of the strings in both when it orders the frame.
		full = full + name;
	}
	char buffer[128];
	full.mCopyCharStr(buffer, 127);
	RECT rect;
	fn_004b7161(buffer, &rect);
	rect.top += height;
	rect.bottom += height;
	((fn_004b7f9e_Rect *)&rect)->fn_004b7f9e((fn_004b7f9e_Rect *)&numberRect);
	int width = InlineWidth(rect) + 2;

	int entityTeam = entity->fTeam;
	int ownTeam = own->fTeam;
	int relation = gObject_0090be60->fn_00427581(ownTeam, entityTeam);
	bool marked = false;
	if (relation == 5 || relation == 6)
		marked = true;
	if (gObject_0092deb4->vfunction57())
		marked = true;
	else
		kind = 1;
	bool onLeft;
	if (box.right + width > field_1f0[2]) {
		rect.left += box.left - width;
		rect.right += box.left - width;
		if (marked) {
			rect.left -= 9;
			rect.right -= 9;
		}
		onLeft = true;
	} else {
		rect.left += box.right + 2;
		rect.right += box.right + 2;
		if (marked) {
			rect.left += 9;
			rect.right += 9;
		}
		onLeft = false;
	}
	rect.top += box.top;
	rect.bottom += box.top;
	fn_004b71af((int *)&rect);

	int race;
	tEntityShip *ownShip;
	if (!(own->fClassification & 2)
		|| (ownShip = (tEntityShip *)g_008e1060.fn_004249c0(own)) == NULL
		|| (race = ownShip->field_86c) == -2 || race == 23)
		race = 0;
	if (race >= 8 && race <= 15)
		race = 8;
	int row = race * 20;
	tGLSprite *icons = &g_00919f00.field_00;
	icons->mDrawOntoSurface(surface, (const tGLRectI *)field_1f0, box.left, box.bottom - 20, 0, row, 43, 20);
	if (marked) {
		if (onLeft) {
			int column = kind * 9 + 43;
			RECT side = box;
			side.left -= 7;
			icons->mDrawOntoSurface(surface, (const tGLRectI *)field_1f0, side.left, side.bottom - 20, column, row, 9, 20);
		} else {
			int column = kind * 9 + 43;
			RECT side = box;
			side.left += 41;
			icons->mDrawOntoSurface(surface, (const tGLRectI *)field_1f0, side.left, side.bottom - 20, column, row, 9, 20);
		}
	}
	RECT bar;
	bar.left = box.left + 3;
	bar.top = box.top + 7;
	bar.right = box.left + 40;
	bar.bottom = box.top + 11;
	fn_004b802d(surface, entity, &bar, (const tGLRgbQuad *)&g_009186c4);

	RECT label = InlineRect(0, 11, 37, 18);
	label.left = box.left;
	label.right += box.left;
	label.top += box.top;
	label.bottom += box.top;
	tBitmapFontEx *font = fn_005380e3("Arial8");
	if (!font) {
		font = fn_005380dd();
		if (font)
			font->vfunction10();
	}
	const tGLPixFmt &format = surface->mGetPixFmt();
	tGLRgbQuad black;
	black.field_0x00 = 0;
	black.field_0x01 = 0;
	black.field_0x02 = 0;
	black.field_0x03 = 255;
	int pixel = format(black);
	tString type = "X?";
	tEntityShip *ship = (tEntityShip *)g_008e1060.fn_004249c0(entity);
	if (ship) {
		type = ship->field_87d;
	} else {
		if (entity->fClassification & 4)
			fn_004cbd87("ShipType", 0, type);
		if ((entity->fClassification & 0x10) || (entity->fClassification & 0x8000)) {
			fn_004cbd87("ShipType", 1, type);
			if (field_4a8)
				g_0084b47c->vfunction7(0x85, -1);
		}
	}
	fn_005381a3((int)surface, font, InlineWidth(box), label.left, label.top, pixel, 1, 4, type.mWideStr(), type.mStrLen(), &label, 0, 1);
	if (font)
		font->vfunction11();
	dc.mSetFgColor((const tGLRgbQuad &)g_009186c4);
	if (onLeft) {
		dc.mSetTextAlign(2);
		dc.mTextOut(rect.right, rect.top + height, text.mCharStr(), -1, 1);
	} else {
		dc.mSetTextAlign(0);
		dc.mTextOut(rect.left, rect.top + height, text.mCharStr(), -1, 1);
	}
	((fn_004b7f9e_Rect *)&box)->fn_004b7f9e((fn_004b7f9e_Rect *)&rect);
	(field_41c.*AppendRect(fn_004afac9))((const tPoint4 *)&box, id);
	int *hit = fn_004ad89d();
	if (hit && id == hit[6])
		return entry;
	return NULL;
}

}	// namespace tState_Namespace_Tactical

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
