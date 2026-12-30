// Unit:      unsorted/fn_004B8000.cpp
// Functions: 0x004b802d to 0x004b85f1, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <windows.h>
#include <stdlib.h>
#include "unsorted/fn_00919f00_object.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tGLDC.h"
#include "unsorted/tGLPixFmt.h"
#include "unsorted/tGLSurface.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tState_Tactical.h"

class fn_004b70ac_Surface;
void fn_004b70ac(fn_004b70ac_Surface *surface, int color, RECT *rect);
int fn_0043244f();

extern tEntityMgr g_008e1060;
extern double g_00c7c148;	// the current time
extern const tGLRgbQuad g_007a167c;
extern const tGLRgbQuad g_007a1680;
extern const tGLRgbQuad g_007a1684;
extern const tGLRgbQuad g_007a1688;

// HYPOTHESIS: the state of the network traffic display (0x004b8115): the time of the last count, the
// highest value of each bar, the third bar's colour above 480, and the number of counts.
extern int g_00919fc8;
extern unsigned long g_00919fcc;
extern unsigned long g_00919fd0;
extern unsigned long g_00919fd4;
extern unsigned long g_00919fd8;
extern char g_00919fdc;

// HYPOTHESIS: inline helpers for a rectangle, as the members of tRect in unsorted/tVisObject.h.
static inline unsigned char InlineIsEmpty(const RECT &rect)
{
	return rect.left >= rect.right || rect.top >= rect.bottom;
}

static inline int InlineWidth(const RECT &rect)
{
	int width = rect.right - rect.left;
	return width >= 0 ? width : 0;
}

static inline void InlineSet(RECT &rect, int left, int top, int right, int bottom)
{
	rect.left = left;
	rect.top = top;
	rect.right = right;
	rect.bottom = bottom;
}

// Draws a bar: the outline at half the colour's brightness, then the inside, filled outline by
// outline, up to the fraction the ship's slot 23 returns.
// HYPOTHESIS: the parameter types, from the calls that take them.
// FUNCTION: STARFLEETOP 0x004b802d
void fn_004b802d(tGLSurface *surface, tEntity *entity, const RECT *bounds, const tGLRgbQuad *color)
{
	RECT rect = *bounds;
	const tGLPixFmt &format = surface->mGetPixFmt();
	unsigned long pixel = format(*color);
	tGLRgbQuad dark = *color;
	dark.field_0x02 >>= 1;
	dark.field_0x01 >>= 1;
	dark.field_0x00 >>= 1;
	unsigned long darkPixel = format(dark);
	fn_004b70ac((fn_004b70ac_Surface *)surface, darkPixel, &rect);
	float level = 0.0f;
	tEntityShip *ship = (tEntityShip *)g_008e1060.fn_004249c0(entity);
	if (ship && ship->vfunction70() < 9)
		level = ship->vfunction24();
	int width = InlineWidth(rect) - 2;
	rect.left++;
	rect.top++;
	// 1.5 * 2^23: adding it rounds a float and leaves the integer in the low mantissa bits.
	float round = width * level + 12582912.0f;
	rect.right = rect.left + *(short *)&round;
	rect.bottom--;
	while (!InlineIsEmpty(rect)) {
		fn_004b70ac((fn_004b70ac_Surface *)surface, pixel, &rect);
		rect.left++;
		rect.right--;
		rect.top++;
		rect.bottom--;
	}
}

// MATCH-ONLY: the original calls 0x0043244f on gNetControl; the callee is claimed as a free function.
typedef int (tNetControl::*fn_004b8115_method)();
static inline fn_004b8115_method InlineMethod(int (*function)())
{
	union
	{
		int (*function)();
		fn_004b8115_method member;
	} cast;
	cast.function = function;
	return cast.member;
}

namespace tState_Namespace_Tactical
{

// Draws the network traffic: three bars, each with a frame at the highest value so far, and with
// param_2 at 2 the values as numbers. After more than ten counts the highest values start again.
// FUNCTION: STARFLEETOP 0x004b8115
void tState_Tactical::fn_004b8115(tGLSurface *surface, int param_2)
{
	static int count = (gNetControl.*InlineMethod(fn_0043244f))();
	if (count <= 0)
		return;
	if (count > 1)
		count--;
	tGLDC dc;
	dc.mSetSurface(surface);
	dc.mSetTextAlign(10);
	unsigned long other;
	unsigned long value;
	char text[50];
	RECT rect;
	RECT bar;
	gNetControl.fn_004317eb((int)&other, (int)&value);
	if (param_2 == 2) {
		dc.mSetFgColor(g_007a1688);
		_itoa(value, text, 10);
		fn_004b7161(text, &rect);
		rect.left += 0x311;
		rect.right += 0x311;
		rect.top += 0x212;
		rect.bottom += 0x212;
		fn_004b71af((int *)&rect);
		dc.mTextOut(rect.left, rect.top, text, -1, 1);
	}
	if (value > g_00919fcc) {
		if (value > 560)
			value = 560;
		g_00919fcc = value;
	}
	InlineSet(bar, 0x31c, 0x20, 0x31e, value + 0x21);
	fn_004b70ac((fn_004b70ac_Surface *)surface, g_00919f00.field_74, &bar);
	InlineSet(bar, 0x31d, 0x20, 0x31e, value + 0x21);
	fn_004b70ac((fn_004b70ac_Surface *)surface, g_00919f00.field_74, &bar);
	InlineSet(bar, 0x31b, 0x20, 0x31f, g_00919fcc + 0x21);
	fn_004b70ac((fn_004b70ac_Surface *)surface, g_00919f00.field_74, &bar);

	gNetControl.fn_004317ce((int)&other, (int)&value);
	if (param_2 == 2) {
		dc.mSetFgColor(g_007a1680);
		_itoa(value, text, 10);
		fn_004b7161(text, &rect);
		rect.left += 0x311;
		rect.right += 0x311;
		rect.top += 0x21c;
		rect.bottom += 0x21c;
		fn_004b71af((int *)&rect);
		dc.mTextOut(rect.left, rect.top, text, -1, 1);
	}
	if (value > g_00919fd0) {
		if (value > 560)
			value = 560;
		g_00919fd0 = value;
	}
	InlineSet(bar, 0x317, 0x20, 0x319, value + 0x21);
	fn_004b70ac((fn_004b70ac_Surface *)surface, g_00919f00.field_78, &bar);
	InlineSet(bar, 0x318, 0x20, 0x319, value + 0x21);
	fn_004b70ac((fn_004b70ac_Surface *)surface, g_00919f00.field_78, &bar);
	InlineSet(bar, 0x316, 0x20, 0x31a, g_00919fd0 + 0x21);
	fn_004b70ac((fn_004b70ac_Surface *)surface, g_00919f00.field_78, &bar);

	// A float: a double is compared without the copy the original keeps on the FPU stack.
	float now = (float)g_00c7c148;
	if (now > g_00919fc8 + 1000000 || !g_00919fc8) {
		g_00919fdc++;
		g_00919fc8 = (int)g_00c7c148;
	}
	unsigned long delay;
	gNetControl.fn_00431808((int)&delay);
	if (param_2 == 2) {
		tGLDC delayDC;
		delayDC.mSetSurface(surface);
		delayDC.mSetTextAlign(10);
		delayDC.mSetFgColor(g_007a1684);
		_itoa(delay, text, 10);
		fn_004b7161(text, &rect);
		rect.left += 0x311;
		rect.right += 0x311;
		rect.top += 0x226;
		rect.bottom += 0x226;
		fn_004b71af((int *)&rect);
		delayDC.mTextOut(rect.left, rect.top, text, -1, 1);
	}
	if (delay > g_00919fd4) {
		if (delay > 560)
			delay = 560;
		g_00919fd4 = delay;
	}
	unsigned long color = g_00919f00.field_7c;
	if (delay > 480) {
		if (!g_00919fd8) {
			const tGLPixFmt &format = surface->mGetPixFmt();
			g_00919fd8 = format(g_007a167c);
		}
		color = g_00919fd8;
	}
	int height = delay * 280 / 480;
	InlineSet(bar, 0x312, 0x20, 0x314, height + 0x21);
	fn_004b70ac((fn_004b70ac_Surface *)surface, color, &bar);
	InlineSet(bar, 0x313, 0x20, 0x314, height + 0x21);
	fn_004b70ac((fn_004b70ac_Surface *)surface, color, &bar);
	InlineSet(bar, 0x311, 0x20, 0x315, g_00919fd4 + 0x21);
	fn_004b70ac((fn_004b70ac_Surface *)surface, color, &bar);
	if (g_00919fdc > 10) {
		g_00919fdc = 0;
		g_00919fd4 = g_00919fd0 = g_00919fcc = 0;
	}
}

}	// namespace tState_Namespace_Tactical
