#include <windows.h>
#include "Tiger/tcrandsequence.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/tGLSurface.h"
#include "unsorted/tState_Tactical.h"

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
