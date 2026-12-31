#include <windows.h>
#include <stdlib.h>
#include <math.h>
#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "Source/entity/entity_physical.h"
#include "Tiger/tcrandsequence.h"
#include "unsorted/fn_00432316_owner.h"
#include "unsorted/fn_0043240d_owner.h"
#include "unsorted/fn_0043242e_owner.h"
#include "unsorted/fn_0046aa46_view.h"
#include "unsorted/fn_004b2cd3_View.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tGLDC.h"
#include "unsorted/tGLSurface.h"
#include "unsorted/tHUDText_Base.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tObject_00918888.h"
#include "unsorted/tScrollText_Base.h"
#include "unsorted/tState_Tactical.h"

int fn_0046abc5();

void __fastcall fn_004ab4c3(int *self, int unused, int *other);
void __fastcall fn_004afa4e(void *self, int, const tPoint4 *head, int a, int b, int c);

extern tEntityMgr g_008e1060;
extern tHUDText_Base *g_00968d38;
extern tHUDText_Base *g_00968d3c;
extern tScrollText_Base *g_00969088;
extern const tGLRgbQuad g_007a1688;

// 1.5 * 2^23: adding it rounds a float and leaves the integer in the low mantissa bits.
static const float kFloatToInt = 12582912.0f;	// 0x007a1708

// HYPOTHESIS: the view's field of view in degrees, and its near and far distances; loaded from
// memory, so const variables.
const float g_007a170c = 30.0f;
const float g_007a1710 = 1.0f;
const float g_007a1714 = 30000.0f;

// HYPOTHESIS: inline helpers for a rectangle's size, never negative, as in unsorted/tVisObject.h.
static inline int InlineWidth(const RECT &rect)
{
	int width = rect.right - rect.left;
	return width >= 0 ? width : 0;
}

static inline int InlineHeight(const RECT &rect)
{
	int height = rect.bottom - rect.top;
	return height >= 0 ? height : 0;
}

static inline void InlineInset(RECT &rect, int x, int y)
{
	rect.left += x;
	rect.top += y;
	rect.right -= x;
	rect.bottom -= y;
}

// Draws the four corners of a rectangle, set in from its edges, in a 16-bit colour. Each arm is a
// quarter of the side long.
// HYPOTHESIS: the parameter types, as in 0x004b70ac, which draws the whole outline.
// FUNCTION: STARFLEETOP 0x004b900a
void fn_004b900a(tGLSurface *surface, int color, const RECT *bounds)
{
	RECT rect = *bounds;
	int fullWidth = InlineWidth(rect);
	int fullHeight = InlineHeight(rect);
	InlineInset(rect, (int)(fullWidth * 0.1f), (int)(fullHeight * 0.1f));
	int pitch = surface->mGetPitch();
	unsigned char *bits = (unsigned char *)surface->mGetBitsPtr();
	if (!bits)
		return;
	int height = InlineHeight(rect);
	int width = InlineWidth(rect);
	int armX = width >> 2;
	int armY = height >> 2;
	unsigned short *topLeft = (unsigned short *)(bits + rect.top * pitch + rect.left * 2);
	unsigned short *topRight = topLeft + (width - armX);
	unsigned short *bottomLeft = (unsigned short *)((unsigned char *)topLeft + (height - 1) * pitch);
	unsigned short *bottomRight = bottomLeft + (width - armX);
	int i;
	for (i = 0; i < armX; i++) {
		topLeft[i] = (unsigned short)color;
		topRight[i] = (unsigned short)color;
		bottomLeft[i] = (unsigned short)color;
		bottomRight[i] = (unsigned short)color;
	}
	topRight += armX - 1;
	bottomLeft = (unsigned short *)((unsigned char *)bottomLeft - (armY - 1) * pitch);
	bottomRight = bottomLeft + width - 1;
	for (i = 1; i < armY; i++) {
		topLeft = (unsigned short *)((unsigned char *)topLeft + pitch);
		topRight = (unsigned short *)((unsigned char *)topRight + pitch);
		bottomLeft = (unsigned short *)((unsigned char *)bottomLeft + pitch);
		bottomRight = (unsigned short *)((unsigned char *)bottomRight + pitch);
		*topLeft = (unsigned short)color;
		*topRight = (unsigned short)color;
		*bottomLeft = (unsigned short)color;
		*bottomRight = (unsigned short)color;
	}
}

// Draws the four corners as 0x004b900a does, but shaken: each pixel of the horizontal arms is moved
// by up to jitter lines, and the vertical arms wander sideways one pixel a line.
// HYPOTHESIS: the parameter types, as in 0x004b900a; the object at 0x0090be9c is a
// tCRandomSequence, as in 0x004da4b6.
// FUNCTION: STARFLEETOP 0x004b915b
void fn_004b915b(tGLSurface *surface, int color, const RECT *bounds, int jitter)
{
	RECT rect = *bounds;
	int fullWidth = InlineWidth(rect);
	int fullHeight = InlineHeight(rect);
	InlineInset(rect, (int)(fullWidth * 0.1f), (int)(fullHeight * 0.1f));
	int pitch = surface->mGetPitch();
	unsigned char *bits = (unsigned char *)surface->mGetBitsPtr();
	if (!bits)
		return;
	int height = InlineHeight(rect);
	int width = InlineWidth(rect);
	int armX = width >> 2;
	int armY = height >> 2;
	unsigned short *topLeft = (unsigned short *)(bits + rect.top * pitch + rect.left * 2);
	unsigned short *topRight = topLeft + (width - armX);
	unsigned short *bottomLeft = (unsigned short *)((unsigned char *)topLeft + (height - 1) * pitch);
	unsigned short *bottomRight = bottomLeft + (width - armX);
	int i;
	for (i = 0; i < armX; i++) {
		topLeft[(((tCRandomSequence *)g_0090be9c)->mGetRandomInteger(jitter * 2) - jitter) * pitch / 2 + i] = (unsigned short)color;
		topRight[(((tCRandomSequence *)g_0090be9c)->mGetRandomInteger(jitter * 2) - jitter) * pitch / 2 + i] = (unsigned short)color;
		bottomLeft[(((tCRandomSequence *)g_0090be9c)->mGetRandomInteger(jitter * 2) - jitter) * pitch / 2 + i] = (unsigned short)color;
		bottomRight[(((tCRandomSequence *)g_0090be9c)->mGetRandomInteger(jitter * 2) - jitter) * pitch / 2 + i] = (unsigned short)color;
	}
	topRight += armX - 1;
	bottomLeft = (unsigned short *)((unsigned char *)bottomLeft - (armY - 1) * pitch);
	bottomRight = bottomLeft + width - 1;
	int topOffset = ((tCRandomSequence *)g_0090be9c)->mGetRandomInteger(jitter * 2) - jitter;
	int bottomOffset = ((tCRandomSequence *)g_0090be9c)->mGetRandomInteger(jitter * 2) - jitter;
	for (i = 1; i < armY; i++) {
		if (((tCRandomSequence *)g_0090be9c)->mGetRandomInteger(jitter * 2) < topOffset + jitter)
			topOffset--;
		else
			topOffset++;
		if (((tCRandomSequence *)g_0090be9c)->mGetRandomInteger(jitter * 2) < bottomOffset + jitter)
			bottomOffset--;
		else
			bottomOffset++;
		topLeft = (unsigned short *)((unsigned char *)topLeft + pitch);
		topLeft[topOffset] = (unsigned short)color;
		topRight = (unsigned short *)((unsigned char *)topRight + pitch);
		topRight[topOffset] = (unsigned short)color;
		bottomLeft = (unsigned short *)((unsigned char *)bottomLeft + pitch);
		bottomLeft[bottomOffset] = (unsigned short)color;
		bottomRight = (unsigned short *)((unsigned char *)bottomRight + pitch);
		bottomRight[bottomOffset] = (unsigned short)color;
	}
}

// HYPOTHESIS: a getter of a class not yet identified; the symbol table records it as a
// fastcall free function taking the object, which callers in other units also use.
// FUNCTION: STARFLEETOP 0x004b94dc
int __fastcall fn_004b94dc(void *self)
{
	return *(int *)((char *)self + 0x88);
}

namespace tState_Namespace_Tactical
{

// HYPOTHESIS: an inline helper: whether a rectangle has nothing in it.
static inline bool InlineIsEmpty(const RECT &rect)
{
	return rect.left >= rect.right || rect.top >= rect.bottom;
}

// Draws the network times, one number a line: the network time scaled by the setting, the two
// values the network control's object reports, and the differences between them.
// FUNCTION: STARFLEETOP 0x004b94e3
void tState_Tactical::fn_004b94e3(tGLSurface *surface, int param_2)
{
	double now = ((fn_00432316_owner *)&gNetControl)->fn_00432316();
	unsigned long value = (unsigned long)(param_2 * (now * 0.001));
	tGLDC dc;
	dc.mSetSurface(surface);
	dc.mSetTextAlign(10);
	dc.mSetFgColor(g_007a1688);
	char text[50];
	RECT rect;
	_itoa(value, text, 10);
	fn_004b7161(text, &rect);
	rect.top += 0x3c;
	rect.bottom += 0x3c;
	rect.left += 0x2ee;
	rect.right += 0x2ee;
	fn_004b71af((int *)&rect);
	dc.mTextOut(rect.left, rect.top, text, -1, 1);

	value = ((fn_0043240d_owner *)&gNetControl)->fn_0043240d();
	_itoa(value, text, 10);
	fn_004b7161(text, &rect);
	rect.left += 0x2ee;
	rect.right += 0x2ee;
	rect.top += 0x46;
	rect.bottom += 0x46;
	fn_004b71af((int *)&rect);
	dc.mTextOut(rect.left, rect.top, text, -1, 1);

	unsigned long difference = (unsigned long)(value - now);
	_itoa(difference, text, 10);
	fn_004b7161(text, &rect);
	rect.left += 0x2ee;
	rect.right += 0x2ee;
	rect.top += 0x50;
	rect.bottom += 0x50;
	fn_004b71af((int *)&rect);
	dc.mTextOut(rect.left, rect.top, text, -1, 1);

	unsigned long delay = ((fn_0043242e_owner *)&gNetControl)->fn_0043242e();
	_itoa(delay, text, 10);
	fn_004b7161(text, &rect);
	rect.left += 0x2ee;
	rect.right += 0x2ee;
	rect.top += 0x5a;
	rect.bottom += 0x5a;
	fn_004b71af((int *)&rect);
	dc.mTextOut(rect.left, rect.top, text, -1, 1);

	value = (unsigned long)(value - now - ((fn_0043242e_owner *)&gNetControl)->fn_0043242e());
	_itoa(value, text, 10);
	fn_004b7161(text, &rect);
	rect.left += 0x2ee;
	rect.right += 0x2ee;
	rect.top += 0x64;
	rect.bottom += 0x64;
	fn_004b71af((int *)&rect);
	dc.mTextOut(rect.left, rect.top, text, -1, 1);
}

// HYPOTHESIS: a global tMatrix at 0x00919ff0; its name is not known.
// FUNCTION: STARFLEETOP 0x004b9767
// FUNCTION: STARFLEETOP 0x004b9778
tMatrix g_00919ff0;

extern const double g_007a1700;
extern const double g_007a13a8;
extern const double g_007977c8;

// HYPOTHESIS: half the field of view in radians; its name is not known.
// FUNCTION: STARFLEETOP 0x004b978f
double g_00919fe8 = g_007a170c * g_007977c8 * g_007a13a8 * g_007a1700;

// HYPOTHESIS: the tangent of the angle above; its name is not known.
// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no parenthesis.
#define g_00919fe0_VALUE tan( g_00919fe8 )
// FUNCTION: STARFLEETOP 0x004b97b3
double g_00919fe0 = g_00919fe0_VALUE;

// Fits the 3D view into a rectangle: clips it to field_1e0, keeps the result in field_1f0, sets the
// viewport and the projection, and places the texts along the bottom edge. Returns false when there
// is no view or nothing is left of the rectangle.
// FUNCTION: STARFLEETOP 0x004b97cc
bool tState_Tactical::fn_004b97cc(int *rect)
{
	tView3D *view = (tView3D *)fn_0046aa46();
	if (!view)
		return false;
	RECT clipped;
	((fn_004b7f9e_Rect *)field_1e0)->fn_004b99a4((fn_004b7f9e_Rect *)&clipped, (fn_004b7f9e_Rect *)rect);
	if (InlineIsEmpty(clipped))
		return false;
	RECT &bounds = *(RECT *)field_1f0;
	bounds = clipped;
	int height = InlineHeight(bounds);
	int width = InlineWidth(bounds);
	view->mSetViewport(width, height, field_1f0[0], field_1f0[1]);
	view->mSetPerspective(g_007a170c, g_007a1710, g_007a1714);
	((fn_004b2cd3_View *)field_200)->fn_004b2cd3(g_007a170c, g_007a1710, (float)width, (float)height);
	((fn_0092f478_object *)field_360)->fn_004afdb6(g_007a170c, g_007a1710, g_007a1714, (fn_004b7f9e_Rect *)field_1f0);
	((tCameraMgr *)gObject_00918888)->vfunction3(width, height);

	RECT text;
	text.left = field_1f0[0] + 10;
	text.bottom = field_1f0[3] - 20;
	text.right = text.left + 0xdf;
	text.top = text.bottom - (fn_0046abc5() <= 640 ? 100 : 160);
	g_00968d3c->vfunction6(text.left, text.top, text.right, text.bottom);

	RECT scroll;
	scroll.left = field_1f0[2] - 300;
	scroll.bottom = field_1f0[3] - 20;
	scroll.right = scroll.left + 290;
	scroll.top = scroll.bottom - (fn_0046abc5() <= 640 ? 200 : 300);
	g_00969088->vfunction10(scroll.left, scroll.top, scroll.right, scroll.bottom);

	text.bottom = text.top - 10;
	text.top = text.bottom - 150;
	g_00968d38->vfunction6(text.left, text.top, text.right, text.bottom);
	return true;
}

}	// namespace tState_Namespace_Tactical

// Writes the intersection of this rectangle and the one given into out.
// FUNCTION: STARFLEETOP 0x004b99a4
void fn_004b7f9e_Rect::fn_004b99a4(fn_004b7f9e_Rect *out, const fn_004b7f9e_Rect *other) const
{
	if (left < other->left)
		out->left = other->left;
	else
		out->left = left;
	if (top < other->top)
		out->top = other->top;
	else
		out->top = top;
	if (right > other->right)
		out->right = other->right;
	else
		out->right = right;
	if (bottom > other->bottom)
		out->bottom = other->bottom;
	else
		out->bottom = bottom;
}

// HYPOTHESIS: the class's implicit assignment operator, out of line; written memberwise as the
// compiler generates it (the point arrays element by element through tPoint3's operator=).
// FUNCTION: STARFLEETOP 0x004b9d12
fn_0092f478_object &fn_0092f478_object::fn_004b9d12( fn_0092f478_object *other )
{
	field_00 = other->field_00;
	field_04 = other->field_04;
	field_08 = other->field_08;
	field_0c = other->field_0c;
	field_10 = other->field_10;
	field_14 = other->field_14;
	field_18 = other->field_18;
	field_1c = other->field_1c;
	field_20 = other->field_20;
	field_24 = other->field_24;
	field_28 = other->field_28;
	field_2c = other->field_2c;
	field_30 = other->field_30;
	int i;
	for ( i = 0; i < 4; i++ )
		field_40[i] = other->field_40[i];
	for ( i = 0; i < 4; i++ )
		field_70[i] = other->field_70[i];
	for ( i = 0; i < 4; i++ )
		field_a0[i] = other->field_a0[i];
	return *this;
}

// MATCH-ONLY: 0x004ab4c3 and 0x004afa4e are claimed as free __fastcall functions with a dummy edx
// argument, which would load edx here; the original calls them as members of the rectangle and of
// the array.
typedef void (fn_004b7f9e_Rect::*tRectClip)(int *other);
static inline tRectClip RectClip(void (__fastcall *function)(int *, int, int *))
{
	union
	{
		void (__fastcall *function)(int *, int, int *);
		tRectClip member;
	} clip;
	clip.function = function;
	return clip.member;
}

typedef void (fn_004afa40_Array::*tArrayAppend)(const tPoint4 *head, int a, int b, int c);
static inline tArrayAppend ArrayAppend(void (__fastcall *function)(void *, int, const tPoint4 *, int, int, int))
{
	union
	{
		void (__fastcall *function)(void *, int, const tPoint4 *, int, int, int);
		tArrayAppend member;
	} append;
	append.function = function;
	return append.member;
}

namespace tState_Namespace_Tactical
{

// Finds the rectangle an entity covers on the screen, 16 to 256 pixels a side, clips it to the
// view and appends it to field_410 with its centre and the entity's ID.
// FUNCTION: STARFLEETOP 0x004b9e11
void tState_Tactical::fn_004b9e11(tEntity *entity)
{
	tPoint3 pos;
	tPhysicalEntity *physical = (tPhysicalEntity *)g_008e1060.fn_004249c0(entity);
	if (physical)
		pos = physical->vfunction29(tPoint3(0.0f, 0.0f, 0.0f), false);
	else
		pos = entity->fCurrPos;
	tPoint3 view;
	field_294.mTransform(view, pos);
	float radius = entity->vfunction14();
	RECT rect;
	tPoint4 screen;
	tPoint3 corner;
	corner.z = view.z;
	corner.x = view.x - radius;
	corner.y = view.y + radius;
	field_31c.mTransform(screen, corner);
	double scale = 1.0 / screen.w;
	screen.x *= scale;
	screen.y *= scale;
	float roundX = kFloatToInt + screen.x;
	float roundY = kFloatToInt + screen.y;
	rect.left = *(short *)&roundX;
	rect.top = *(short *)&roundY;
	tPoint3 opposite;
	opposite.x = view.x + radius;
	opposite.y = view.y - radius;
	opposite.z = view.z;
	field_31c.mTransform(screen, opposite);
	scale = 1.0 / screen.w;
	screen.x *= scale;
	screen.y *= scale;
	roundX = kFloatToInt + screen.x;
	roundY = kFloatToInt + screen.y;
	rect.right = *(short *)&roundX;
	rect.bottom = *(short *)&roundY;
	if (rect.right - rect.left < 16)
	{
		int grow = 8 - (rect.right - rect.left) / 2;
		rect.left -= grow;
		rect.top -= grow;
		rect.right += grow;
		rect.bottom += grow;
	}
	int x = (InlineWidth(rect) >> 1) + rect.left;
	int y = (InlineHeight(rect) >> 1) + rect.top;
	if (InlineWidth(rect) > 256)
	{
		if (rect.left < rect.right)
		{
			rect.left = x - 128;
			rect.right = x + 128;
		}
		else
		{
			rect.left = x + 128;
			rect.right = x - 128;
		}
	}
	if (InlineHeight(rect) > 256)
	{
		if (rect.top < rect.bottom)
		{
			rect.top = y - 128;
			rect.bottom = y + 128;
		}
		else
		{
			rect.top = y + 128;
			rect.bottom = y - 128;
		}
	}
	(((fn_004b7f9e_Rect *)&rect)->*RectClip(fn_004ab4c3))(field_1f0);
	if (rect.left < rect.right && rect.top < rect.bottom)
		(field_410.*ArrayAppend(fn_004afa4e))((const tPoint4 *)&rect, x, y, entity->fID);
}

}	// namespace tState_Namespace_Tactical
