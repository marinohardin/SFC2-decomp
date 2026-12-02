#include "Tiger/tvectormath.h"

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
