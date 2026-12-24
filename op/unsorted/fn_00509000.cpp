#include <math.h>
#include "Tiger/tvectormath.h"

// HYPOTHESIS: normalizes a 2D vector; a short one becomes (1, 0). The original pops the scale off
// the floating-point stack before it restores esi; this build restores esi first.
// FUNCTION: STARFLEETOP 0x005096a9
void fn_005096a9(tPoint2 *p)
{
	double length = sqrt(p->x * p->x + p->y * p->y);
	if (length > 1e-8f) {
		double scale = 1.0 / length;
		p->x *= scale;
		p->y *= scale;
	} else {
		p->x = 1.0f;
		p->y = 0.0f;
	}
}

// HYPOTHESIS: two corner points (a box); the original class is not known.
struct fn_005096fb_Box
{
	tPoint3	m00;
	tPoint3	m0c;

	void fn_005096fb(float a, float b, float c, const tPoint3 *p);
};

// FUNCTION: STARFLEETOP 0x005096fb
void fn_005096fb_Box::fn_005096fb(float a, float b, float c, const tPoint3 *p)
{
	m00.mSet(a, b, c);
	m0c = *p;
}
