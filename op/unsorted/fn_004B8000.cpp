// Unit:      unsorted/fn_004B8000.cpp
// Functions: 0x004b802d to 0x004b85f1, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <windows.h>
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tGLPixFmt.h"
#include "unsorted/tGLSurface.h"

class fn_004b70ac_Surface;
void fn_004b70ac(fn_004b70ac_Surface *surface, int color, RECT *rect);

extern tEntityMgr g_008e1060;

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
